#include "FileManager.h"

#include "models/Admin.h"
#include "utils/StringUtils.h"

#include <filesystem>
#include <fstream>
#include <set>
#include <stdexcept>
#include <system_error>
#include <utility>

using namespace std;
namespace fs = std::filesystem;

namespace jolmerl {
namespace {

// Read every non-empty line and cut it into fields.
bool readRecords(const string& path, size_t fieldCount, vector<vector<string>>& records,
                 string& error)
{
    records.clear();
    error_code code;
    const bool exists = fs::exists(path, code);
    if (code) {
        error = "Cannot check " + path;
        return false;
    }
    if (!exists)
        return true; // nothing saved yet

    ifstream file(path, ios::binary);
    if (!file) {
        error = "Cannot open " + path;
        return false;
    }
    string line;
    for (int number = 1; getline(file, line); ++number) {
        // A real return inside a field is saved as \r, so this one is only a line ending.
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;
        vector<string> fields;
        if (!splitLine(line, fields) || fields.size() != fieldCount) {
            error = path + " line " + to_string(number) + " is damaged";
            return false;
        }
        records.push_back(std::move(fields));
    }
    if (file.bad()) {
        error = "Cannot read " + path;
        return false;
    }
    return true;
}

// Join each record into one line and save the whole file safely.
bool writeRecords(const string& path, const vector<vector<string>>& records, string& error)
{
    string content;
    for (const auto& fields : records)
        content += joinFields(fields) + '\n';
    if (writeFileSafely(path, content))
        return true;
    error = "Cannot save " + path;
    return false;
}

// Digits only. stoi alone would accept "12abc".
int toNumber(const string& text)
{
    if (text.empty() || text.size() > 9 || text.find_first_not_of("0123456789") != string::npos)
        throw invalid_argument("not a number");
    return stoi(text);
}

// Like toNumber, but the number must be 1 or more.
int positive(const string& text)
{
    const int number = toNumber(text);
    if (number < 1)
        throw invalid_argument("must be 1 or more");
    return number;
}

// The file for one user: <folder>/<userId>.txt.
string userFile(const string& folder, int userId)
{
    return (fs::path(folder) / (to_string(userId) + ".txt")).string();
}

}

// Save a file safely. Write a temporary file first, then swap it in.
// The old file is kept as a backup until the swap works.
bool writeFileSafely(const string& path, const string& content)
{
    const string temporary = path + ".tmp";
    const string backup = path + ".bak";
    {
        ofstream file(temporary, ios::binary);
        if (!file)
            return false;
        file.write(content.data(), static_cast<streamsize>(content.size()));
        file.close();
        if (!file)
            return false;
    }
    error_code code;
    const bool hadOld = fs::exists(path, code);
    if (hadOld) {
        // On this Windows compiler, rename may not replace a file, so move the old one aside.
        fs::remove(backup, code);
        fs::rename(path, backup, code);
        if (code)
            return false;
    }
    fs::rename(temporary, path, code);
    if (code) {
        if (hadOld)
            fs::rename(backup, path, code); // put the old file back
        return false;
    }
    if (hadOld)
        fs::remove(backup, code);
    return true;
}

// Read users.txt into a list of users (an admin becomes an Admin object).
// If one line is damaged, nothing is loaded.
bool loadUsers(const string& path, UserList& users, string& error)
{
    // If the computer stopped during a save, only the backup may be left.
    // Stop here, so an empty list is never saved over real accounts.
    if (!fs::exists(path) && fs::exists(path + ".bak")) {
        error = path + " is missing but a .bak copy exists. Rename the .bak file back.";
        return false;
    }
    vector<vector<string>> records;
    if (!readRecords(path, 4, records, error))
        return false;

    UserList loaded;
    set<int> ids;
    set<string> names;
    try {
        for (const auto& field : records) {
            const int id = positive(field[0]);
            if (!ids.insert(id).second || !names.insert(field[1]).second)
                throw invalid_argument("the same ID or username appears twice");
            if (field[3] == "admin")
                loaded.push_back(make_unique<Admin>(id, field[1], field[2]));
            else
                loaded.push_back(make_unique<User>(id, field[1], field[2], field[3]));
        }
    } catch (const exception& problem) {
        error = path + ": " + problem.what();
        return false;
    }
    users = std::move(loaded);
    return true;
}

// Write all users to users.txt, one line for each.
bool saveUsers(const string& path, const UserList& users, string& error)
{
    vector<vector<string>> records;
    for (const auto& user : users)
        records.push_back({to_string(user->id()), user->username(), user->passwordHash(),
                           user->role()});
    return writeRecords(path, records, error);
}

// Read books.txt into a vector of books. If one line is damaged, nothing is loaded.
bool loadBooks(const string& path, vector<Book>& books, string& error)
{
    vector<vector<string>> records;
    if (!readRecords(path, 10, records, error))
        return false;

    vector<Book> loaded;
    set<int> ids;
    try {
        for (const auto& field : records) {
            const int id = positive(field[0]);
            if (!ids.insert(id).second)
                throw invalid_argument("the same book ID appears twice");
            loaded.emplace_back(id, field[1], field[2], field[3], field[4], field[5],
                                positive(field[6]), toNumber(field[7]), toNumber(field[8]),
                                field[9]);
        }
    } catch (const exception& problem) {
        error = path + ": " + problem.what();
        return false;
    }
    books = std::move(loaded);
    return true;
}

// Write all books to books.txt (only their information, not their text).
bool saveBooks(const string& path, const vector<Book>& books, string& error)
{
    vector<vector<string>> records;
    for (const auto& book : books)
        records.push_back({to_string(book.getID()), book.getTitle(), book.getAuthor(),
                           book.getCategory(), book.getFilepath(), book.getFiletype(),
                           to_string(book.getTotalpage()), to_string(book.getPostedby()),
                           to_string(book.getYear()), book.getDescrip()});
    return writeRecords(path, records, error);
}

// Read books.txt straight into the Library.
bool loadBooks(const string& path, Library& library, string& error)
{
    vector<Book> books;
    if (!loadBooks(path, books, error)) // checks the whole file first
        return false;
    for (const auto& book : books) {
        if (!library.addBook(book)) {
            error = "The Library already has book " + to_string(book.getID());
            return false;
        }
    }
    return true;
}

// Write the whole Library to books.txt.
bool saveBooks(const string& path, const Library& library, string& error)
{
    return saveBooks(path, library.getAllBooks(), error);
}

// Read one user's history file. The first line is the newest book.
bool loadHistory(const string& folder, int userId, vector<ReadingPosition>& records, string& error)
{
    vector<vector<string>> lines;
    if (!readRecords(userFile(folder, userId), 2, lines, error))
        return false;
    vector<ReadingPosition> loaded;
    set<int> ids;
    try {
        for (const auto& field : lines) {
            const ReadingPosition record{positive(field[0]), positive(field[1])};
            if (!ids.insert(record.bookId).second)
                throw invalid_argument("a book appears twice");
            loaded.push_back(record);
        }
    } catch (const exception& problem) {
        error = userFile(folder, userId) + ": " + problem.what();
        return false;
    }
    records = std::move(loaded);
    return true;
}

// Write one user's history file, newest book first.
bool saveHistory(const string& folder, int userId, const vector<ReadingPosition>& records,
                 string& error)
{
    if (userId < 1) {
        error = "User ID must be 1 or more";
        return false;
    }
    vector<vector<string>> lines;
    for (const auto& record : records)
        lines.push_back({to_string(record.bookId), to_string(record.lastPage)});
    return writeRecords(userFile(folder, userId), lines, error);
}

// Read one user's playlist file, in the order the books were added.
bool loadPlaylist(const string& folder, int userId, vector<int>& bookIds, string& error)
{
    vector<vector<string>> lines;
    if (!readRecords(userFile(folder, userId), 1, lines, error))
        return false;
    vector<int> loaded;
    set<int> ids;
    try {
        for (const auto& field : lines) {
            const int id = positive(field[0]);
            if (!ids.insert(id).second)
                throw invalid_argument("a book appears twice");
            loaded.push_back(id);
        }
    } catch (const exception& problem) {
        error = userFile(folder, userId) + ": " + problem.what();
        return false;
    }
    bookIds = std::move(loaded);
    return true;
}

// Write one user's playlist file, in the order the books were added.
bool savePlaylist(const string& folder, int userId, const vector<int>& bookIds, string& error)
{
    if (userId < 1) {
        error = "User ID must be 1 or more";
        return false;
    }
    vector<vector<string>> lines;
    for (int id : bookIds)
        lines.push_back({to_string(id)});
    return writeRecords(userFile(folder, userId), lines, error);
}

}
