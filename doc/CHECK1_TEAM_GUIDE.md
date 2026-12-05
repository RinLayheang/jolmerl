# JolMerl Check 1: team guide

Everything for Check 1, for all four members. Based on the Notion board and GitHub on **30 November 2026**.

**Check 1 was due 20 November. It has passed.** The board shows **23 of 24** Check 1 cards not completed. Tell your teacher honestly and show what works.

"How to check" and the code in this guide are **help written from the cards and the code**. Each owner should read it, type or copy it **in their own files**, test it, and be able to explain it. Follow your class rules about AI help.

## 1. What must work at Check 1

The proposal says:

> **Demo:** Log in as user and admin. The account survives a restart.

| Part | Owner |
|---|---|
| Server, file save and load, login | Meas (Rin owns the Crow pages and routes) |
| `Book` and `Library` classes | Liem |
| History linked list tests | An |
| Login, dashboard and book list pages | Rin |

## 2. How the parts connect

```mermaid
flowchart LR
    P["Rin<br/>pages"] --> R["Rin<br/>Crow routes"]
    R --> L["Liem<br/>Library of Books"]
    R --> U["Meas<br/>register, login, session"]
    L --> F["Meas<br/>FileManager"]
    U --> F
    F --> D[("books.txt<br/>users.txt")]
    H["An<br/>History list + tests"]
```

An example with everyone: **"A new user registers."**

1. Rin's page sends the form. Rin's route checks it.
2. The route calls Meas's `registerUser`.
3. Meas hashes the password, creates a `User` and saves `users.txt`.
4. Meas creates a session. Rin's route sends the cookie.
5. After a restart, Meas loads `users.txt`, so the user can log in again.

For books: Meas's `loadBooks` reads `books.txt` into Liem's `Library`; Rin's route asks the `Library` and shows the page.

An's History list is **tested alone** at Check 1. The website uses it later.

## 3. Where we are now

| Part | State |
|---|---|
| Rin's pages and routes | Work on Rin's computer with **temporary** books and accounts. **Not committed or pushed**, so teammates cannot see them yet |
| `Book` | Written. It does not check bad values yet |
| `Library` | Has Git conflict markers and bugs; does not compile |
| `User` | Partly written |
| `Admin` | Does not compile |
| `History` | Partly written, with bugs |
| `FileManager`, text helpers, real sessions | Not written |
| Tests for Library and History | Not written |

## 4. Order of work

| Step | Who | Do this | Why first |
|---|---|---|---|
| 1 | Meas | Fix `Admin` so the project builds | It breaks the build |
| 1 | Liem | Fix the `Library` conflict markers and delete | It cannot be used now |
| 1 | An | Fix History insertion; write tests | Needs nobody |
| 1 | Rin | Commit, push and open a pull request | Others need the route names |
| 2 | Meas | Agree the text file format; write the text helpers | Saving needs it |
| 3 | Meas | Save and load users; register; login; sessions; admin check | Needed for the demo |
| 3 | Liem | Add `getAllBooks`, finish `Book` checks and Library tests | Needed for the book list |
| 4 | Meas | Save and load books into `Library` | Needs steps 1 to 3 |
| 5 | Rin | Replace temporary functions with the real ones | Needs steps 3 and 4 |
| 6 | Everyone | Test the demo together, including a restart | |

Steps with the **same number can happen at the same time**.

## 5. Liem: Book and Library (6 cards)

**Your job in one sentence:** hold all books in **our own doubly linked list**.

**Files:** `models/Book.h/.cpp`, `ds/Library.h/.cpp`, `tests/test_library.cpp`

| Card | In simple words | Now | How to check |
|---|---|---|---|
| Book constructors and accessors | Create a book; read private data with getters; refuse bad values | Getters exist; no checks | Empty title and type `doc` are refused |
| `addBook` | Add at the end; refuse a duplicate ID | Written; `size` not raised | Add 1 and 5; the same ID gives `false` |
| `findBook` | Find by ID or return `nullptr` | Written | Found, missing, empty list |
| `updateBook` | Change data; keep the ID and links | Written | New title; missing ID gives `false` |
| `deleteBook` | Remove and reconnect | Has bugs | Only, first, middle, last, missing |
| Cleanup and tests | Destructor frees all nodes; no unsafe copy; console test | No test | All tests pass |

**Do:**

1. In `Library.h` and `Library.cpp`, remove the lines `<<<<<<<`, `=======`, `>>>>>>>` **and the old placeholder part** between `<<<<<<<` and `=======`. Keep the real code.
2. Apply the fixes in **Appendix B**.
3. Add checks to the `Book` constructor and to updates: text not empty, type `txt` or `pdf`, pages 1 or more. (Not in the appendix: write this yourself.)
4. Keep the getter names (`getID`, `getTitle`, ...). Rin's code uses them.

**Rin needs from you:** `findBook` and `getAllBooks`.

**Tell the teacher:** "Each node has a book, `prev` and `next`. I keep `head` and `tail`. To delete, I first find the node, then connect its neighbours, then free it. The destructor deletes every node."

**Questions to practise:** Why `nullptr` checks? What changes when you delete the first node? Why is copying the list not allowed?

## 6. Meas: server build, files and accounts (10 cards)

**Your job in one sentence:** make accounts real and **keep data after a restart**.

You have the most cards, so **start with the ones the demo needs** and ask the team for help with testing.

**Files:** `models/User.*`, `models/Admin.*`, `storage/FileManager.*`, `utils/StringUtils.h`, `utils/Session.h`, `data/`, `CMakeLists.txt`

| Order | Card | In simple words | How to check |
|---|---|---|---|
| 1 | Repair assembler, clean CMake build | The project builds from nothing; write the commands in the README | A clean build finishes |
| 2 | User and Admin inheritance | Private or protected data; `Admin : public User` | Appendix A test |
| 3 | TXT parsing and escaping | Cut a line into fields safely | `\|`, new line and empty field survive |
| 4 | FileManager user load/save | `users.txt` ⇄ list of users | Save, restart, load |
| 5 | Account registration | Check, refuse duplicates, **hash**, save | New account survives restart |
| 6 | Login verification | Check password against the hash | Right works; wrong fails |
| 7 | Sessions and logout | One token per browser | After logout the old token fails |
| 8 | Admin permission checks | Tell routes if the user is admin | Normal user is refused |
| 9 | FileManager catalog load/save | `books.txt` ⇄ `Library` | Books remain after restart |
| 10 | History and playlist load/save | Save per user | **Waits for An's lists**; do last |

On a computer where the build already works, card 1 still needs the check and the written commands. Card 10 needs History saving and a `Playlist`, which has later due dates. **Ask your teacher or team whether it can be finished after the demo.**

**Names Rin's routes expect** (in `namespace jolmerl`):

```cpp
bool loadBooks(const string& path, Library& library);
bool registerUser(const string& username, const string& password, string& error);
const User* verifyLogin(const string& username, const string& password); // nullptr = failed
const User* findUserById(int id);
string createSession(int userId);
int findUserId(const string& token); // -1 = not signed in
void destroySession(const string& token);
```

A returned `User*` must stay valid while the route uses it.

**Password rule:** never save the real password. Save a **hash** made by a real password-hashing function. Do **not** use `std::hash`. Agree with your team and teacher which library to use.

**Useful example:** `TeamApiPreview.cpp` (Rin's temporary code) shows how these names behave. It is **not secure**: do not copy its password handling. Appendix D shows the text-field helpers. The study guide shows a simple save and load example.

**Still to answer:** The register form has a `name`, but `User` has none. Keep the CSRF and cookie method that Rin uses?

**Tell the teacher:** "At start we load the files into memory. After a change we save. We store a password hash. A session token tells the server which user sends a request."

## 7. An: History linked list (2 cards)

**Your job in one sentence:** a doubly linked list of what a user has read, **tested without the website**.

**Files:** `ds/History.h/.cpp`, `tests/test_history.cpp`

| Card | In simple words | How to check |
|---|---|---|
| History node ownership and insertion | Nodes hold book ID and last page, with `prev`, `next`; list has `head`, `tail`, `current`; add and clean up | 0, 1 and many records have correct links |
| Console tests | Test insertion, walking both ways, edge cases and cleanup | Test program passes without Crow |

**Do:**

1. Apply **Appendix C**: it checks the last node, so a book is not added twice.
2. Start a list with `History history(0);`.
3. Save the test as `tests/test_history.cpp` and run it.

**Later cards (not Check 1):** fix `removeBook` so it lowers `size` and moves `current`; `updatePage`, clear, back, forward, resume. Also agree with Liem: `History` uses a **text** book ID, but `Book` uses a **number**.

**Tell the teacher:** "The newest book is added at `head`. If the book is already there, I only change its page. The test reads forward from `head` and backward from `tail`, so both links are checked. The destructor frees the nodes."

## 8. Rin: pages and Crow routes (5 cards)

**Your job in one sentence:** the pages, and the C++ routes that connect them to the team.

| Card | What works now (temporary data) | Left to finish |
|---|---|---|
| Template and route contract | Names written in `TEMPLATE_VARIABLES.md` | Team confirms; open questions |
| Connect Crow | Routes registered; pages and styles load | Load real data at start |
| Shared layout and admin dashboard | Menu, footer; normal user blocked | Real admin check and books |
| Home and book detail | Search, filter, details, not found | Real `Library` data |
| Login and register | Forms, errors, logout | Real accounts that survive restart |

**49 route checks passed** with temporary data. That does not prove the real connection works.

**Do:** commit only the code files, push, open a pull request. Tell Meas you changed `CMakeLists.txt` (it leaves out `Admin.cpp`) and the backend README. After Meas's fix, add `Admin.cpp` back.

**Tell the teacher:** "The browser sends a request. My route checks it, calls the team's function, and puts the result into an HTML page. For now, books and accounts are temporary."

## 9. Everyone (1 card)

"Create frontend and backend structure and skeletons" is **Completed**.

## 10. Git: how to join the work

Each member works on **their own branch**, never directly on `main`.

```powershell
git switch main
```

```powershell
git pull
```

```powershell
git switch -c yourname/check1
```

Change **only your files**. Test. Then commit those files, push the branch and open a pull request. Another member reads it before merging. If you see `<<<<<<<` in a file, **fix it before committing**.

## 11. Final team test

Use made-up passwords only. Run this **after** the real code is connected.

| # | Test | Expected |
|---|---|---|
| 1 | Build from a clean folder | No errors |
| 2 | Library test and History test | All pass |
| 3 | Home page | Books from `books.txt` |
| 4 | Search and open a book; open a wrong ID | Correct page; not found |
| 5 | Register a new user | Signed in |
| 6 | **Stop the server, start it, log in again** | **Works** |
| 7 | Open `users.txt` | No plain password |
| 8 | Log in as admin | Dashboard opens |
| 9 | Normal user opens `/admin` | Refused |
| 10 | Log out, then open `/admin` | Login page |

Today test 6 **fails**, because accounts are not saved.

## 12. Script for your team meeting

1. "Check 1's demo is: log in as user and admin, and the account survives a restart." (section 1)
2. "This is how our parts connect." (section 2)
3. "This is what works and what does not." (section 3)
4. "This is the order." (section 4)
5. Each person reads their own section and says **in their own words** what they will do.
6. Agree: who needs help, the file format, the password hashing method, and **a date for each step**.

---

## Appendix A: Meas, make `Admin` compile

In `models/User.h`, add `virtual`:

```cpp
virtual bool isAdmin() const{return role_ == "admin";}
```

In `models/Admin.h`, add a constructor inside `public:` and keep the existing function:

```cpp
Admin(int id, string username, string password)
    : User(id, username, password, "admin") {}

bool isAdmin() const noexcept override { return true; }
```

`virtual` and `override` let a `User` pointer call the Admin version. Tested: an `Admin` held as a `User` pointer reports admin. Then add `src/models/Admin.cpp` back to `CMakeLists.txt`.

## Appendix B: Liem, Library fixes

Four changes after removing the conflict markers.

**B1.** In `Library.h`: add `#include <string>` and `#include <vector>`; then add inside `public:`:

```cpp
// A copy would delete the same nodes twice, so copying is not allowed.
Library(const Library&) = delete;
Library& operator=(const Library&) = delete;

std::vector<Book> getAllBooks() const; // oldest first
int getSize() const { return size; }
```

**B2.** In `addBook`, add `size++;` just before the final `return true;`.

**B3 and B4.** Replace the whole `deleteBook`, and add `getAllBooks`:

```cpp
    void Library::deleteBook(int id){
        // Step 1: search until we find the ID
        Node* current = head;
        while (current != nullptr && current->book.getID() != id) {
            current = current->next;
        }
        if (current == nullptr) {
            return; // empty list, or no book with this ID
        }

        // Step 2: connect the node before to the node after
        if (current->prev != nullptr) {
            current->prev->next = current->next;
        } else {
            head = current->next; // we delete the first node
        }

        // Step 3: connect the node after to the node before
        if (current->next != nullptr) {
            current->next->prev = current->prev;
        } else {
            tail = current->prev; // we delete the last node
        }

        // Step 4: free the memory
        delete current;
        size--;
    }

    std::vector<Book> Library::getAllBooks() const {
        std::vector<Book> books;
        for (Node* current = head; current != nullptr; current = current->next) {
            books.push_back(current->book);
        }
        return books;
    }
```

**Test:** save as `tests/test_library.cpp`:

```cpp
#include <iostream>
#include <string>

#include "ds/Library.h"

using namespace std;
using namespace jolmerl;

int failed = 0;
void check(bool ok, const string& name) {
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
    if (!ok) failed++;
}

Book make(int id, const string& title) {
    return Book(id, title, "Author", "Study", "data/books/x.txt", "txt", 3, 0);
}

// The IDs in order, for example "1 2 3 "
string ids(const Library& library) {
    string text;
    for (const auto& book : library.getAllBooks()) text += to_string(book.getID()) + " ";
    return text;
}

int main() {
    Library library;
    library.deleteBook(1);
    check(library.getSize() == 0 && library.findBook(1) == nullptr, "empty list is safe");

    check(library.addBook(make(1, "A")) && ids(library) == "1 ", "add one");
    library.deleteBook(1);
    check(ids(library) == "" && library.getSize() == 0, "delete the only book");

    for (int id = 1; id <= 5; id++) library.addBook(make(id, "Book"));
    check(!library.addBook(make(3, "Again")) && library.getSize() == 5, "duplicate ID refused");
    check(library.findBook(4) != nullptr && library.findBook(9) == nullptr, "find");
    check(library.updateBook(2, "New", "B", "C", "p", "txt", 1, 0, 2026, "d")
          && library.findBook(2)->getTitle() == "New", "update");
    library.deleteBook(1);
    check(ids(library) == "2 3 4 5 ", "delete first");
    library.deleteBook(4);
    check(ids(library) == "2 3 5 ", "delete middle");
    library.deleteBook(5);
    check(ids(library) == "2 3 ", "delete last");
    library.deleteBook(99);
    check(ids(library) == "2 3 " && library.getSize() == 2, "delete missing ID");
    check(library.addBook(make(6, "After")) && ids(library) == "2 3 6 ", "add after deleting");
    return failed;
}
```

```powershell
g++ -std=c++17 -I jolmerl_backend/src jolmerl_backend/tests/test_library.cpp jolmerl_backend/src/ds/Library.cpp jolmerl_backend/src/models/Book.cpp -o test_library.exe; if ($?) { .\test_library.exe }
```

## Appendix C: An, History insertion

Replace the whole `addOrUpdate` in `ds/History.cpp`:

```cpp
bool History::addOrUpdate(string BID, int Lpage){

    // Look at every node, including the last one.
    for (Node* c = head; c != nullptr; c = c->next) {
        if (c->getbookid() == BID) {
            c->lastPage = Lpage;
            current = c;
            return true;
        }
    }

    Node* mybook = new Node(BID, Lpage);
    if (head == nullptr) {          // check the pointer, not size
        head = tail = current = mybook;
    } else {                        // put the new book at the front
        mybook->next = head;
        head->prev = mybook;
        head = current = mybook;
    }
    size++;
    return true;
}
```

`search` is empty now and must return a value. A simple body:

```cpp
bool History::search(string BID){
    for (Node* n = head; n != nullptr; n = n->next) {
        if (n->getbookid() == BID) return true;
    }
    return false;
}
```

**Test:** save as `tests/test_history.cpp`:

```cpp
#include <iostream>
#include <string>

#include "ds/History.h"

using namespace std;
using namespace jolmerl;

int failed = 0;
void check(bool ok, const string& name) {
    cout << (ok ? "PASS " : "FAIL ") << name << endl;
    if (!ok) failed++;
}

// Read forward from head, for example "3 2 1 "
string forwardIds(History& history) {
    string text;
    for (Node* n = history.head; n != nullptr; n = n->next) text += n->getbookid() + " ";
    return text;
}

// Read backward from tail. This proves the prev links are correct.
string backwardIds(History& history) {
    string text;
    for (Node* n = history.tail; n != nullptr; n = n->prev) text += n->getbookid() + " ";
    return text;
}

int main() {
    History history(0); // start with 0 books
    check(history.head == nullptr && history.tail == nullptr, "empty list");

    history.addOrUpdate("1", 1);
    check(history.head == history.tail && history.size == 1, "one record");

    history.addOrUpdate("2", 1);
    history.addOrUpdate("3", 1);
    check(forwardIds(history) == "3 2 1 " && backwardIds(history) == "1 2 3 ", "links both ways");

    history.addOrUpdate("1", 7); // "1" is the LAST node
    check(history.size == 3 && history.tail->lastPage == 7, "update last node, no duplicate");

    history.clearNodes();
    check(history.head == nullptr && history.tail == nullptr && history.current == nullptr, "cleanup");
    return failed;
}
```

```powershell
g++ -std=c++17 -I jolmerl_backend/src jolmerl_backend/tests/test_history.cpp jolmerl_backend/src/ds/History.cpp -o test_history.exe; if ($?) { .\test_history.exe }
```

## Appendix D: Meas, safe text fields (example)

One possible rule: save `\` as `\\`, `|` as `\p`, and a new line as `\n`. Agree it as a team first.

```cpp
// Make text safe for one field:  \ -> \\   | -> \p   new line -> \n
string escapeField(const string& text) {
    string out;
    for (char ch : text) {
        if (ch == '\\') out += "\\\\";
        else if (ch == '|') out += "\\p";
        else if (ch == '\n') out += "\\n";
        else if (ch != '\r') out += ch;
    }
    return out;
}

// Cut one line at each | and turn the safe text back.
vector<string> splitLine(const string& line) {
    vector<string> fields(1);
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == '|') {
            fields.push_back("");
        } else if (line[i] == '\\' && i + 1 < line.size()) {
            const char code = line[++i];
            fields.back() += code == 'p' ? '|' : code == 'n' ? '\n' : code;
        } else {
            fields.back() += line[i];
        }
    }
    return fields;
}
```

It needs `<string>`, `<vector>` and `using namespace std;`. Tested with a `|`, a new line, a backslash and an empty field.
