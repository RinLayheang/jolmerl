// Console tests for the user model, text helpers, files, accounts and sessions.
// No Crow server is needed. It works inside a new temporary folder.
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

#include "models/Admin.h"
#include "storage/AccountStore.h"
#include "utils/PasswordHash.h"
#include "utils/Session.h"
#include "utils/StringUtils.h"

using namespace std;
using namespace jolmerl;
namespace fs = std::filesystem;

int failed = 0;
void check(bool ok, const string& name)
{
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
    if (!ok) failed++;
}

string readAll(const string& path)
{
    ifstream file(path, ios::binary);
    return string(istreambuf_iterator<char>(file), istreambuf_iterator<char>());
}

void put(const string& path, const string& text)
{
    ofstream(path, ios::binary) << text;
}

bool rejects(int id, const string& name, const string& hash, const string& role)
{
    try { User user(id, name, hash, role); }
    catch (const invalid_argument&) { return true; }
    return false;
}

int main()
{
    const fs::path folder = fs::temp_directory_path() / ("jolmerl-test-" + randomHex(6));
    fs::create_directories(folder);
    const string users = (folder / "users.txt").string();
    const string books = (folder / "books.txt").string();
    string error;

    cout << "-- User and Admin" << endl;
    Admin admin(1, "boss", "hash");
    User normal(2, "dara", "hash");
    const User* pointer = &admin;
    check(pointer->isAdmin() && !normal.isAdmin() && admin.role() == "admin", "inheritance");
    check(rejects(0, "a", "h", "user") && rejects(1, "  ", "h", "user") &&
          rejects(1, "a", "", "user") && rejects(1, "a", "h", "boss"), "bad values refused");
    check(adminPermission(nullptr) == Permission::NotSignedIn &&
          adminPermission(&normal) == Permission::NotAdmin &&
          adminPermission(pointer) == Permission::Allowed, "admin permission results");

    cout << "-- Text fields" << endl;
    const vector<string> original{"1", "a | b", "two\nlines\r", "back\\slash", "", "\\p"};
    vector<string> back;
    const string line = joinFields(original);
    check(splitLine(line, back) && back == original && line.find('\n') == string::npos,
          "pipes, new lines, backslashes and empty fields survive");
    check(!splitLine("bad\\q", back) && !splitLine("ends\\", back), "bad codes refused");

    cout << "-- Password hashing" << endl;
    // A published PBKDF2-HMAC-SHA256 test value (password, salt, 1 round).
    check(verifyPassword("password",
          "pbkdf2-sha256$1$73616c74$120fb6cffcf8b32c43e7225256c4f837a86548c92ccc35480805987cb70be17b"),
          "matches the standard test value");
    const string first = hashPassword("test-pass-123");
    const string second = hashPassword("test-pass-123");
    check(first != second && first.find("test-pass-123") == string::npos, "salted, no plain text");
    check(verifyPassword("test-pass-123", first) && !verifyPassword("test-pass-124", first),
          "right password accepted, wrong refused");
    check(!verifyPassword("x", "") && !verifyPassword("x", "plain") &&
          !verifyPassword("x", "pbkdf2-sha256$0$aa$bb") &&
          !verifyPassword("x", "pbkdf2-sha256$99999999999$aa$bb"), "damaged hashes refused");

    cout << "-- Accounts" << endl;
    int daraId = 0;
    {
        AccountStore store;
        check(store.load(users, error) && store.empty(), "missing users.txt means no accounts");
        check(store.registerUser("dara_1", "test-pass-123", error), "register");
        check(!store.registerUser("dara_1", "other-pass-123", error) &&
              error == "That username is already taken.", "duplicate refused");
        check(!store.registerUser("Bad Name", "test-pass-123", error) &&
              !store.registerUser("ok_name", "short", error), "bad input refused");
        check(store.addAccount("boss", "boss-pass-123", "admin", error), "setup can add an admin");
        const User* found = store.verifyLogin("dara_1", "test-pass-123");
        check(found && !found->isAdmin(), "login works");
        daraId = found ? found->id() : 0;
        check(!store.verifyLogin("dara_1", "wrong-pass-123") &&
              !store.verifyLogin("nobody", "test-pass-123"), "wrong login refused");
    }
    check(readAll(users).find("test-pass-123") == string::npos &&
          readAll(users).find("boss-pass-123") == string::npos, "no password in users.txt");
    {
        AccountStore store; // like starting the program again
        check(store.load(users, error), "load again");
        const User* dara = store.verifyLogin("dara_1", "test-pass-123");
        const User* boss = store.verifyLogin("boss", "boss-pass-123");
        check(dara && dara->id() == daraId, "account survives a restart");
        check(boss && boss->isAdmin() && dynamic_cast<const Admin*>(boss), "admin loads as Admin");
        check(store.findUserById(daraId) == dara && !store.findUserById(999), "find by ID");
    }
    {
        const string bad = (folder / "bad.txt").string();
        for (const string text : {"1|a|h\n", "x|a|h|user\n", "1|a|h|king\n",
                                  "1|a|h|user\n1|b|h|user\n", "1|a|h|user\n2|a|h|user\n"}) {
            put(bad, text);
            AccountStore store;
            check(!store.load(bad, error) && !store.registerUser("new_one", "test-pass-123", error)
                  && readAll(bad) == text, "damaged file is refused and left unchanged");
        }
        AccountStore store;
        check(store.load((folder / "no_such_folder" / "users.txt").string(), error) &&
              !store.registerUser("dara_2", "test-pass-123", error) && store.empty(),
              "failed save: no account is kept");
    }

    cout << "-- Sessions" << endl;
    SessionStore sessions;
    const string one = sessions.create(1);
    const string two = sessions.create(1);
    const string other = sessions.create(2);
    check(one.size() == 64 && one != two, "long, different tokens");
    check(sessions.findUserId(one) == 1 && sessions.findUserId(other) == 2, "each browser has its own");
    sessions.destroy(one);
    check(sessions.findUserId(one) == -1 && sessions.findUserId(two) == 1 &&
          sessions.findUserId("") == -1 && sessions.findUserId("made-up") == -1, "logout and unknown");

    cout << "-- Books" << endl;
    vector<Book> list{
        Book(2, "A | B", "Sok \\ Dara", "Study", "data/books/2.txt", "txt", 3, 0, 2026, "line 1\nline 2"),
        Book(1, "\xE1\x9E\x80", "Author", "Story", "data/books/1.pdf", "pdf", 9, 2, 0, "")};
    vector<Book> loaded;
    check(saveBooks(books, list, error) && loadBooks(books, loaded, error) && loaded.size() == 2 &&
          loaded[0].getID() == 2 && loaded[0].getTitle() == "A | B" &&
          loaded[0].getAuthor() == "Sok \\ Dara" && loaded[0].getDescrip() == "line 1\nline 2" &&
          loaded[1].getTitle() == "\xE1\x9E\x80" && loaded[1].getTotalpage() == 9,
          "books survive save and load, order kept");
    Library library;
    check(loadBooks(books, library, error) && library.findBook(1) && library.findBook(2) &&
          !library.findBook(3), "load into the Library linked list");
    put(books, "1|T|A|C|p|doc|3|0|0|\n");
    check(!loadBooks(books, loaded, error) && loaded.size() == 2, "bad book refused, list unchanged");

    cout << "-- History and playlist" << endl;
    const string dir = folder.string();
    vector<ReadingPosition> history{{5, 2}, {1, 7}}, historyBack;
    check(saveHistory(dir, 3, history, error) && loadHistory(dir, 3, historyBack, error) &&
          historyBack.size() == 2 && historyBack[0].bookId == 5 && historyBack[1].lastPage == 7,
          "history keeps order and pages");
    check(saveHistory(dir, 4, {}, error) && loadHistory(dir, 3, historyBack, error) &&
          historyBack.size() == 2, "each user has a separate file");
    check(saveHistory(dir, 3, {}, error) && loadHistory(dir, 3, historyBack, error) &&
          historyBack.empty(), "empty history saved");
    const string playlistDir = (folder / "playlist").string();
    fs::create_directories(playlistDir);
    vector<int> ids;
    check(savePlaylist(playlistDir, 3, {4, 2, 9}, error) && loadPlaylist(playlistDir, 3, ids, error)
          && ids == vector<int>({4, 2, 9}), "playlist keeps order");
    check(loadPlaylist(playlistDir, 99, ids, error) && ids.empty(), "missing file is empty");
    check(!saveHistory(dir, 0, history, error), "bad user ID refused");

    check(!fs::exists(users + ".tmp") && !fs::exists(users + ".bak"), "no leftover files");
    fs::remove_all(folder);
    cout << (failed ? "SOME TESTS FAILED" : "ALL TESTS PASSED") << endl;
    return failed ? 1 : 0;
}
