// TEMPORARY versions of the teammates' functions, so the pages can be built and
// tested now. THIS IS NOT REAL SECURITY:
//   - passwords are kept as plain text in memory (the real code must hash them)
//   - accounts and sessions disappear when the server stops
// Never type a real password here. Replace this file before the final project.

#include "TeamApi.h"

#include <map>
#include <mutex>
#include <random>

using namespace std;

namespace jolmerl {
namespace {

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

struct Account {
    User user;
    string password; // temporary only: plain text, in memory
};

// The server handles requests on more than one thread, so lock before use.
mutex storeMutex;

// std::map never moves its items, so a User pointer stays valid.
map<int, Account>& accounts()
{
    // Demo accounts, the same as the Python demo.
    static map<int, Account> all{
        {1, {User(1, "reader", "preview-only", "user"), "jolmerl-demo"}},
        {2, {User(2, "admin", "preview-only", "admin"), "jolmerl-demo"}},
    };
    return all;
}

map<string, int>& sessions()
{
    static map<string, int> all; // token -> user id
    return all;
}

}

vector<Book> getAllBooks()
{
    return sampleBooks();
}

const Book* findBook(int id)
{
    for (const auto& book : sampleBooks())
        if (book.getID() == id)
            return &book;
    return nullptr;
}

bool registerUser(const string& username, const string& password, string& error)
{
    const lock_guard<mutex> lock(storeMutex);
    for (const auto& entry : accounts())
        if (entry.second.user.username() == username) {
            error = "That username is already taken.";
            return false;
        }
    const int id = accounts().rbegin()->first + 1;
    accounts().emplace(id, Account{User(id, username, "preview-only", "user"), password});
    return true;
}

const User* verifyLogin(const string& username, const string& password)
{
    const lock_guard<mutex> lock(storeMutex);
    for (const auto& entry : accounts())
        if (entry.second.user.username() == username && entry.second.password == password)
            return &entry.second.user;
    return nullptr;
}

const User* findUserById(int id)
{
    const lock_guard<mutex> lock(storeMutex);
    const auto found = accounts().find(id);
    return found == accounts().end() ? nullptr : &found->second.user;
}

string randomToken()
{
    static const char digits[] = "0123456789abcdef";
    random_device source;
    uniform_int_distribution<int> pick(0, 15);
    string token(32, '0');
    for (char& ch : token)
        ch = digits[pick(source)];
    return token;
}

string createSession(int userId)
{
    const string token = randomToken();
    const lock_guard<mutex> lock(storeMutex);
    sessions()[token] = userId;
    return token;
}

int findUserId(const string& token)
{
    const lock_guard<mutex> lock(storeMutex);
    const auto found = sessions().find(token);
    return found == sessions().end() ? -1 : found->second;
}

void destroySession(const string& token)
{
    const lock_guard<mutex> lock(storeMutex);
    sessions().erase(token);
}

}
