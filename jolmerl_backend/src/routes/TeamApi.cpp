// Connects the Crow routes to the team's code:
//   books      -> Library (linked list), saved in data/books.txt        (Liem, Meas)
//   book files -> data/books/<id>.txt or .pdf                            (Meas)
//   accounts   -> AccountStore, saved as password hashes in data/users.txt (Meas)
//   sessions   -> SessionStore, in memory                                (Meas)
//   history    -> History (linked list), saved in data/history/<userId>.txt (An, Meas)
//   playlist   -> Playlist (linked list), saved in data/playlist/<userId>.txt (An, Meas)
// checkUpload() and splitPages() are here until the team decides where they belong.

#include "TeamApi.h"

#include "ds/History.h"
#include "ds/Library.h"
#include "ds/Playlist.h"
#include "storage/AccountStore.h"
#include "storage/FileManager.h"
#include "utils/PasswordHash.h"
#include "utils/Session.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <utility>

using namespace std;
namespace fs = std::filesystem;

namespace jolmerl {
namespace {

// The server handles requests on more than one thread.
mutex storeMutex; // lock before using the books or the reading history

fs::path dataFolder; // set once by startData()
Library library;     // all books, in our doubly linked list
int highestId = 0;   // highest book ID seen since the server started

// Sample books copied from the Python demo (mockups/demo_data.py).
// Arguments: id, title, author, category, filePath, fileType, totalPages,
// postedBy, year, description. The file paths and page counts are placeholders.
const vector<Book>& sampleBooks()
{
    static const vector<Book> books{
        {1, "The Last Lighthouse", "Mara Reyes", "Adventure", "data/books/1.txt", "txt", 3, 0, 2026,
         "A storm isolates a young keeper on a remote island."},
        {2, "Letters from a Small Town", "Eli Navarro", "Literary", "data/books/2.txt", "txt", 3, 0, 2026,
         "A stack of old letters brings two neighbors together."},
        {3, "The Quiet Wild", "June Park", "Nature", "data/books/3.txt", "txt", 3, 0, 2026,
         "Field notes from a year spent listening to the forest."},
        {4, "A Map of Small Things", "Nora Bell", "Travel", "data/books/4.pdf", "pdf", 3, 0, 2026,
         "An illustrated guide to the overlooked details of a city."},
        {5, "Midnight at Platform Nine", "Amir Cole", "Mystery", "data/books/5.txt", "txt", 3, 0, 2026,
         "A train arrives with an empty carriage and a single clue."},
        {6, "The Paper Garden", "Sofia Chen", "Literary", "data/books/6.txt", "txt", 3, 0, 2026,
         "An artist rebuilds her childhood garden one paper flower at a time."},
        {7, "Beyond the Blue Ridge", "Tomas Vale", "Adventure", "data/books/7.txt", "txt", 3, 0, 2026,
         "Two hikers follow an unmarked trail through the mountains."},
        {8, "The Bookshop on Willow Lane", "Nina Imani", "Literary", "data/books/8.txt", "txt", 3, 0, 2026,
         "A forgotten book changes the plans of a reluctant bookseller."},
        {9, "The Geometry of Rain", "Milo Tran", "Science", "data/books/9.txt", "txt", 3, 0, 2026,
         "A field guide to everyday weather, from fog to flash floods."},
        {10, "Where the River Turns", "Lena Sok", "Travel", "data/books/10.txt", "txt", 3, 0, 2026,
         "An account of life along a river and the people who rely on it."},
        {11, "A House of Clocks", "Owen Reed", "Mystery", "data/books/11.txt", "txt", 3, 0, 2026,
         "Every clock in an inherited house stops at a different hour."},
        {12, "Field Notes on Light", "Ada Lim", "Science", "data/books/12.txt", "txt", 3, 0, 2026,
         "Simple observations that explain why the sky changes color."},
        {13, "The Orchard Keeper", "Ivy Dara", "Nature", "data/books/13.txt", "txt", 3, 0, 2026,
         "A gardener describes the rhythms of an orchard across four seasons."},
        {14, "The Northbound Ferry", "Sam Rowan", "Adventure", "data/books/14.txt", "txt", 3, 0, 2026,
         "A shy passenger sets out to return a suitcase before dawn."},
    };
    return books;
}

// Sample text for the TXT books, from the Python demo. '\f' starts a new page.
string sampleText(const Book& book)
{
    return book.getDescrip() + "\n\nBy morning, the wind had cleared the street. A bell rang twice, "
        "and the sound carried farther than it should have. There was time to turn back, but the "
        "road ahead looked different in the light.\f" +
        book.getDescrip() + "\n\nThe next entry in the notebook had no date. There was only an "
        "address, a sketch of the doorway, and a sentence underlined three times: ask what "
        "happened after the rain.\f" +
        book.getDescrip() + "\n\nAt dusk, the answer was finally clear. The thing they had spent "
        "the day looking for had been waiting where the journey began. They walked back slowly, "
        "knowing there would be more to see tomorrow.";
}

// The one account store used by the whole server.
AccountStore& accountStore()
{
    static AccountStore store;
    return store;
}

// The one session store (who is logged in) used by the whole server.
SessionStore& sessionStore()
{
    static SessionStore store;
    return store;
}

// Paths of the data files and folders.
string booksFile() { return (dataFolder / "books.txt").string(); }
string historyFolder() { return (dataFolder / "history").string(); }
string playlistFolder() { return (dataFolder / "playlist").string(); }
map<int, int> bookViewCounts; // book id -> views (lock storeMutex)
string viewsFile() { return (dataFolder / "views.txt").string(); }
string draftsFolder() { return (dataFolder / "drafts").string(); }

// The file of one draft. Built from two numbers only, so a request cannot point elsewhere.
fs::path draftPath(int userId, int draftId)
{
    return fs::path(draftsFolder()) / (to_string(userId) + "_" + to_string(draftId) + ".txt");
}

// Built from the ID and type only, so nothing in a request or in books.txt
// can point outside data/books/.
fs::path bookPath(int id, const string& type)
{
    return dataFolder / "books" / (to_string(id) + (type == "pdf" ? ".pdf" : ".txt"));
}

// Read a whole file into 'content'. Returns false if it cannot be opened.
bool readWholeFile(const fs::path& path, string& content)
{
    ifstream file(path, ios::binary);
    if (!file)
        return false;
    content.assign(istreambuf_iterator<char>(file), istreambuf_iterator<char>());
    return !file.bad();
}

// First start only: put the 14 sample books and their files into data/.
// The marker file stops them coming back after an admin deletes every book.
bool addSampleBooks(string& error)
{
    const fs::path marker = dataFolder / "books" / ".seeded";
    if (library.getSize() > 0 || fs::exists(marker))
        return true;

    string samplePdf;
    if (!readWholeFile(JOLMERL_FRONTEND_DIR "/mockups/demo-sample.pdf", samplePdf)) {
        error = "The sample PDF is missing.";
        return false;
    }
    for (const auto& book : sampleBooks()) {
        const string content = book.getFiletype() == "pdf" ? samplePdf : sampleText(book);
        if (!writeFileSafely(bookPath(book.getID(), book.getFiletype()).string(), content)) {
            error = "A sample book file could not be saved.";
            return false;
        }
        library.addBook(book);
    }
    if (!jolmerl::saveBooks(booksFile(), library, error))
        return false;
    writeFileSafely(marker.string(), "sample books added\n");
    cout << "Added the 14 sample books." << endl;
    return true;
}

// ----- reading history: one History list for each user -----

struct UserHistory {
    History list;
    bool damaged = false; // a damaged file is never saved over
};

map<int, unique_ptr<UserHistory>> histories; // loaded when first needed

// Lock storeMutex before calling.
UserHistory& historyOf(int userId)
{
    auto& slot = histories[userId];
    if (!slot) {
        slot = make_unique<UserHistory>();
        vector<ReadingPosition> records;
        string error;
        if (!loadHistory(historyFolder(), userId, records, error)) {
            slot->damaged = true;
            cerr << "History not loaded: " << error << endl;
        }
        // The file starts with the newest record. addOrUpdate adds at the front,
        // so add the oldest first.
        for (auto record = records.rbegin(); record != records.rend(); ++record)
            slot->list.addOrUpdate(to_string(record->bookId), record->lastPage);
    }
    return *slot;
}

bool writeHistory(int userId) // lock storeMutex before calling
{
    UserHistory& history = historyOf(userId);
    if (history.damaged)
        return false;
    vector<ReadingPosition> records;
    for (Node* node = history.list.head; node != nullptr; node = node->next)
        records.push_back({stoi(node->getbookid()), node->lastPage});
    string error;
    if (saveHistory(historyFolder(), userId, records, error))
        return true;
    cerr << error << endl;
    return false;
}


// ----- playlist: one Playlist list for each user -----

struct UserPlaylist {
    Playlist list;
    bool damaged = false; // a damaged file is never saved over
};

map<int, unique_ptr<UserPlaylist>> playlists; // loaded when first needed

// Lock storeMutex before calling.
UserPlaylist& playlistOf(int userId)
{
    auto& slot = playlists[userId];
    if (!slot) {
        slot = make_unique<UserPlaylist>();
        vector<int> ids;
        string error;
        if (!loadPlaylist(playlistFolder(), userId, ids, error)) {
            slot->damaged = true;
            cerr << "Playlist not loaded: " << error << endl;
        }
        for (int id : ids)
            slot->list.addBooktoplaylist(to_string(id));
    }
    return *slot;
}

bool writePlaylist(int userId) // lock storeMutex before calling
{
    UserPlaylist& playlist = playlistOf(userId);
    if (playlist.damaged)
        return false;
    vector<int> ids;
    for (const string& id : playlist.list.allBookIDs())
        ids.push_back(stoi(id));
    string error;
    if (savePlaylist(playlistFolder(), userId, ids, error))
        return true;
    cerr << error << endl;
    return false;
}

} // end of the private helpers

// Prepare the data folder, load books and accounts, and make the demo data on the first start.
bool startData(string& error)
{
    // JOLMERL_DATA_DIR can point tests at another folder.
    const char* chosen = getenv("JOLMERL_DATA_DIR");
    dataFolder = chosen && *chosen ? chosen : JOLMERL_DATA_DIR;
    error_code code;
    for (const char* name : {"books", "history", "playlist", "drafts"})
        fs::create_directories(dataFolder / name, code);

    {
        const lock_guard<mutex> lock(storeMutex);
        if (!loadBooks(booksFile(), library, error) || !addSampleBooks(error))
            return false;
        for (const auto& book : library.getAllBooks())
            highestId = max(highestId, book.getID());
    }

    {
        // views.txt has one line per book: "<id> <count>". A missing file means no views yet.
        ifstream in(viewsFile());
        int id = 0, count = 0;
        const lock_guard<mutex> lock(storeMutex);
        while (in >> id >> count)
            if (id > 0 && count > 0)
                bookViewCounts[id] = count;
    }

    if (!accountStore().load((dataFolder / "users.txt").string(), error))
        return false;
    if (accountStore().empty()) {
        // First start only: the same demo accounts as the Python demo, saved as hashes.
        // The password is public, so change this before using real data.
        if (!accountStore().addAccount("reader", "jolmerl-demo", "user", error) ||
            !accountStore().addAccount("admin", "jolmerl-demo", "admin", error))
            return false;
        cout << "Created the demo accounts reader and admin." << endl;
    }
    return true;
}

// ----- books -----

// How many times this book page was opened.
int getBookViews(int bookId)
{
    const lock_guard<mutex> lock(storeMutex);
    const auto found = bookViewCounts.find(bookId);
    return found == bookViewCounts.end() ? 0 : found->second;
}

// Add one view and save the counts. Returns the new total.
int addBookView(int bookId)
{
    const lock_guard<mutex> lock(storeMutex);
    const int total = ++bookViewCounts[bookId];
    ofstream out(viewsFile(), ios::trunc);
    for (const auto& entry : bookViewCounts)
        out << entry.first << ' ' << entry.second << '\n';
    return total;
}

// Give a copy of every book.
vector<Book> getAllBooks()
{
    const lock_guard<mutex> lock(storeMutex);
    return library.getAllBooks();
}

// Find one book by ID. Returns nullptr if there is none.
const Book* findBook(int id)
{
    // Give each server thread its own copy, so an edit or delete by another
    // request cannot change the book while this request is using it.
    // The pointer is valid until the next findBook() call on this thread.
    thread_local unique_ptr<Book> copy;
    const lock_guard<mutex> lock(storeMutex);
    const Book* found = library.findBook(id);
    if (!found)
        return nullptr;
    copy = make_unique<Book>(*found);
    return copy.get();
}

// Give the next free book ID.
int nextBookId()
{
    const lock_guard<mutex> lock(storeMutex);
    return ++highestId; // reserved even if the upload later fails
}

// Add a new book and keep the highest ID up to date.
bool addBook(const Book& book)
{
    const lock_guard<mutex> lock(storeMutex);
    return library.addBook(book);
}

// Change a book that is already in the library.
bool updateBook(const Book& book)
{
    const lock_guard<mutex> lock(storeMutex);
    return library.updateBook(book.getID(), book.getTitle(), book.getAuthor(),
                              book.getCategory(), book.getFilepath(), book.getFiletype(),
                              book.getTotalpage(), book.getPostedby(), book.getYear(),
                              book.getDescrip());
}

// Remove a book from the library.
void deleteBook(int id)
{
    const lock_guard<mutex> lock(storeMutex);
    library.deleteBook(id);
}

// Check an uploaded file. Returns "txt" or "pdf", or "" and an error message.
string checkUpload(const string& fileName, const string& content, string& error)
{
    const size_t maxUploadBytes = 5 * 1024 * 1024;
    const size_t dot = fileName.find_last_of('.');
    string type = dot == string::npos ? "" : fileName.substr(dot + 1);
    for (char& ch : type)
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));

    if (type != "txt" && type != "pdf") error = "Choose a TXT or PDF file.";
    else if (content.empty()) error = "The file is empty.";
    else if (content.size() > maxUploadBytes) error = "The file is larger than 5 MB.";
    // A real PDF starts with %PDF-. The name alone proves nothing.
    else if (type == "pdf" && content.compare(0, 5, "%PDF-") != 0) error = "This is not a PDF file.";
    else if (type == "txt" && content.find('\0') != string::npos) error = "This is not a text file.";
    else return type;
    return "";
}

namespace {
// Cut one part into pages, at a line or space when possible.
void addPages(const string& text, size_t pageSize, vector<string>& pages)
{
    size_t start = 0;
    while (text.size() - start > pageSize) {
        size_t cut = text.rfind('\n', start + pageSize);
        if (cut == string::npos || cut < start + pageSize / 2)
            cut = text.rfind(' ', start + pageSize);
        if (cut == string::npos || cut < start + pageSize / 2) {
            cut = start + pageSize;
            // Do not cut inside one letter: Khmer letters use 3 bytes in UTF-8.
            while (cut > start + 1 && (static_cast<unsigned char>(text[cut]) & 0xC0) == 0x80)
                cut--;
        }
        pages.push_back(text.substr(start, cut - start));
        start = cut;
        while (start < text.size() && (text[start] == ' ' || text[start] == '\n'))
            start++;
    }
    if (start < text.size())
        pages.push_back(text.substr(start));
}
}

// Cut a text into pages. A form feed starts a new page.
vector<string> splitPages(const string& text, size_t pageSize)
{
    vector<string> pages;
    size_t start = 0;
    // A form feed character always starts a new page.
    while (pageSize > 0 && start <= text.size()) {
        size_t end = text.find('\f', start);
        if (end == string::npos)
            end = text.size();
        addPages(text.substr(start, end - start), pageSize, pages);
        start = end + 1;
    }
    if (pages.empty())
        pages.push_back("");
    return pages;
}

// Save the book list to books.txt.
bool saveBooks()
{
    const lock_guard<mutex> lock(storeMutex);
    string error;
    if (jolmerl::saveBooks(booksFile(), library, error))
        return true;
    cerr << error << endl;
    return false;
}

// Save the file of a book (TXT or PDF) and give back its path.
bool saveBookFile(int bookId, const string& type, const string& content, string& savedPath)
{
    const lock_guard<mutex> lock(storeMutex);
    if (!writeFileSafely(bookPath(bookId, type).string(), content))
        return false;
    error_code code; // remove an older file of the other type
    fs::remove(bookPath(bookId, type == "pdf" ? "txt" : "pdf"), code);
    savedPath = "data/books/" + bookPath(bookId, type).filename().string();
    return true;
}

// Read the file of a book. Returns false if it is missing or empty.
bool readBookFile(const Book& book, string& content)
{
    const lock_guard<mutex> lock(storeMutex);
    return readWholeFile(bookPath(book.getID(), book.getFiletype()), content) && !content.empty();
}

// Delete the file of a book.
bool removeBookFile(const Book& book)
{
    const lock_guard<mutex> lock(storeMutex);
    error_code code;
    fs::remove(bookPath(book.getID(), book.getFiletype()), code);
    return !code;
}

// ----- accounts and sessions -----

// Make a new account.
bool registerUser(const string& username, const string& password, string& error)
{
    return accountStore().registerUser(username, password, error);
}

// Check the username and password. Returns the user or nullptr.
const User* verifyLogin(const string& username, const string& password)
{
    return accountStore().verifyLogin(username, password);
}

// Find a user by ID.
const User* findUserById(int id)
{
    return accountStore().findUserById(id);
}

// Make a random token for a session or for CSRF.
string randomToken()
{
    return randomHex(16); // 32 characters
}

// Start a session for this user and give back its token.
string createSession(int userId)
{
    return sessionStore().create(userId);
}

// Give the user ID for a session token, or -1 if the token is not valid.
int findUserId(const string& token)
{
    return sessionStore().findUserId(token);
}

// End a session (log out).
void destroySession(const string& token)
{
    sessionStore().destroy(token);
}

// ----- reading history -----

// Put a book at the front of the user's history, with the page they are on.
void addToHistory(int userId, int bookId, int page)
{
    const lock_guard<mutex> lock(storeMutex);
    historyOf(userId).list.addOrUpdate(to_string(bookId), page);
}

// The page where the user stopped in this book, or 0.
int getSavedPage(int userId, int bookId)
{
    const lock_guard<mutex> lock(storeMutex);
    return historyOf(userId).list.getSavedPage(to_string(bookId));
}

// Save the user's history to its file.
bool saveHistory(int userId)
{
    const lock_guard<mutex> lock(storeMutex);
    return writeHistory(userId);
}

// Remove a deleted book from every user's history.
void removeFromAllHistories(int bookId)
{
    const lock_guard<mutex> lock(storeMutex);
    // Users with a saved file, and users already loaded.
    set<int> users;
    for (const auto& entry : histories)
        users.insert(entry.first);
    error_code code;
    for (const auto& file : fs::directory_iterator(historyFolder(), code)) {
        const string name = file.path().stem().string();
        if (file.path().extension() == ".txt" && !name.empty() && name.size() <= 9 &&
            name.find_first_not_of("0123456789") == string::npos)
            users.insert(stoi(name));
    }
    for (int userId : users)
        if (historyOf(userId).list.removeBook(to_string(bookId)))
            writeHistory(userId);
}

// Give the user's history, newest first.
vector<HistoryEntry> getHistory(int userId)
{
    const lock_guard<mutex> lock(storeMutex);
    vector<HistoryEntry> entries;
    for (Node* node = historyOf(userId).list.head; node != nullptr; node = node->next)
        entries.push_back({stoi(node->getbookid()), node->lastPage});
    return entries;
}

// Remove one book from the user's history.
bool removeFromHistory(int userId, int bookId)
{
    const lock_guard<mutex> lock(storeMutex);
    return historyOf(userId).list.removeBook(to_string(bookId));
}

// Remove every book from the user's history.
void clearHistory(int userId)
{
    const lock_guard<mutex> lock(storeMutex);
    historyOf(userId).list.clear();
}

// Find the book before or after this one in the history (older or newer).
bool historyNeighbour(int userId, int bookId, bool older, int& otherBookId)
{
    const lock_guard<mutex> lock(storeMutex);
    const string wanted = to_string(bookId);
    // head is the newest book, so "older" follows next and "newer" follows prev.
    for (Node* node = historyOf(userId).list.head; node != nullptr; node = node->next) {
        if (node->getbookid() != wanted)
            continue;
        Node* other = older ? node->next : node->prev;
        if (other == nullptr)
            return false;
        otherBookId = stoi(other->getbookid());
        return true;
    }
    return false;
}

// ----- playlist -----

// Give the user's playlist in order.
vector<int> getPlaylist(int userId)
{
    const lock_guard<mutex> lock(storeMutex);
    vector<int> ids;
    for (const string& id : playlistOf(userId).list.allBookIDs())
        ids.push_back(stoi(id));
    return ids;
}

// True if the book is in the user's playlist.
bool inPlaylist(int userId, int bookId)
{
    const lock_guard<mutex> lock(storeMutex);
    return playlistOf(userId).list.containsBookinplaylist(to_string(bookId));
}

// Add a book at the end of the user's playlist. False if it is already there.
bool addToPlaylist(int userId, int bookId)
{
    const lock_guard<mutex> lock(storeMutex);
    UserPlaylist& playlist = playlistOf(userId);
    if (playlist.list.containsBookinplaylist(to_string(bookId)))
        return false;
    return playlist.list.addBooktoplaylist(to_string(bookId));
}

// Remove one book from the user's playlist.
bool removeFromPlaylist(int userId, int bookId)
{
    const lock_guard<mutex> lock(storeMutex);
    return playlistOf(userId).list.removeBookfromplaylist(to_string(bookId));
}

// Save the user's playlist to its file.
bool savePlaylist(int userId)
{
    const lock_guard<mutex> lock(storeMutex);
    return writePlaylist(userId);
}

// Remove a deleted book from every user's playlist.
void removeFromAllPlaylists(int bookId)
{
    const lock_guard<mutex> lock(storeMutex);
    set<int> users;
    for (const auto& entry : playlists)
        users.insert(entry.first);
    error_code code;
    for (const auto& file : fs::directory_iterator(playlistFolder(), code)) {
        const string name = file.path().stem().string();
        if (file.path().extension() == ".txt" && !name.empty() && name.size() <= 9 &&
            name.find_first_not_of("0123456789") == string::npos)
            users.insert(stoi(name));
    }
    for (int userId : users)
        if (playlistOf(userId).list.removeBookfromplaylist(to_string(bookId)))
            writePlaylist(userId);
}

// Find the book before or after this one in the playlist.
bool playlistNeighbour(int userId, int bookId, bool previous, int& otherBookId)
{
    const lock_guard<mutex> lock(storeMutex);
    Playlist& list = playlistOf(userId).list;
    string other;
    int page = 0;
    if (!list.selectBookfromplaylist(to_string(bookId)))
        return false;
    const bool moved = previous ? list.previousBook_P(other, page) : list.nextBook_P(other, page);
    if (!moved)
        return false;
    otherBookId = stoi(other);
    return true;
}

// ----- drafts (writing a book) -----

namespace {
// Read one draft file: line 1 title, line 2 category, line 3 time, then the text.
bool readDraft(const fs::path& path, int draftId, Draft& draft)
{
    string all;
    if (!readWholeFile(path, all))
        return false;
    const size_t first = all.find('\n');
    const size_t second = first == string::npos ? string::npos : all.find('\n', first + 1);
    const size_t third = second == string::npos ? string::npos : all.find('\n', second + 1);
    if (third == string::npos)
        return false;
    draft.id = draftId;
    draft.title = all.substr(0, first);
    draft.category = all.substr(first + 1, second - first - 1);
    const string time = all.substr(second + 1, third - second - 1);
    draft.updated = time.empty() || time.find_first_not_of("0123456789") != string::npos
                        ? 0 : stoll(time);
    draft.content = all.substr(third + 1);
    return true;
}

// A title or category must stay on one line in the file.
string oneLine(string text)
{
    for (char& ch : text)
        if (ch == '\n' || ch == '\r')
            ch = ' ';
    return text;
}
}

// Save a draft. draftId <= 0 makes a new one. Returns the draft ID, or -1 if it fails.
int saveDraft(int userId, int draftId, const string& title, const string& category,
              const string& content)
{
    const lock_guard<mutex> lock(storeMutex);
    if (draftId > 0) {
        Draft old;
        if (!readDraft(draftPath(userId, draftId), draftId, old))
            return -1; // not this user's draft
    } else {
        // A new draft gets the next number after the user's highest one.
        int highest = 0;
        error_code code;
        const string prefix = to_string(userId) + "_";
        for (const auto& file : fs::directory_iterator(draftsFolder(), code)) {
            const string name = file.path().stem().string();
            if (name.compare(0, prefix.size(), prefix) != 0)
                continue;
            const string number = name.substr(prefix.size());
            if (!number.empty() && number.size() <= 9 &&
                number.find_first_not_of("0123456789") == string::npos)
                highest = max(highest, stoi(number));
        }
        draftId = highest + 1;
    }
    const string text = oneLine(title) + "\n" + oneLine(category) + "\n" +
                        to_string(static_cast<long long>(time(nullptr))) + "\n" + content;
    if (!writeFileSafely(draftPath(userId, draftId).string(), text))
        return -1;
    return draftId;
}

// Read one draft. False if this user has no draft with that ID.
bool getDraft(int userId, int draftId, Draft& draft)
{
    if (draftId <= 0)
        return false;
    const lock_guard<mutex> lock(storeMutex);
    return readDraft(draftPath(userId, draftId), draftId, draft);
}

// All the drafts of one user, newest first.
vector<Draft> getDrafts(int userId)
{
    const lock_guard<mutex> lock(storeMutex);
    vector<Draft> drafts;
    error_code code;
    const string prefix = to_string(userId) + "_";
    for (const auto& file : fs::directory_iterator(draftsFolder(), code)) {
        const string name = file.path().stem().string();
        if (file.path().extension() != ".txt" || name.compare(0, prefix.size(), prefix) != 0)
            continue;
        const string number = name.substr(prefix.size());
        if (number.empty() || number.size() > 9 ||
            number.find_first_not_of("0123456789") != string::npos)
            continue;
        Draft draft;
        if (readDraft(file.path(), stoi(number), draft))
            drafts.push_back(draft);
    }
    sort(drafts.begin(), drafts.end(), [](const Draft& a, const Draft& b) {
        return a.updated != b.updated ? a.updated > b.updated : a.id > b.id;
    });
    return drafts;
}

// Delete one draft. False if it was not there.
bool deleteDraft(int userId, int draftId)
{
    if (draftId <= 0)
        return false;
    const lock_guard<mutex> lock(storeMutex);
    error_code code;
    return fs::remove(draftPath(userId, draftId), code) && !code;
}

}
