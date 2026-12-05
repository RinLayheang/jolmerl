# JolMerl Check 2: team guide

Everything for Check 2, for all four members. Based on the Notion board and GitHub on **30 November 2026** (`main` at `48187d9`).

**Check 2 was due 27 November. It has passed.** All **7** Check 2 cards are "To do" on the board. Check 3 is due **4 December**, so agree your dates now.

"How to check" and the code here are **help written from the cards and the code**. Each owner puts it **in their own files**, tests it and must be able to explain it. Follow your class rules about AI help.

## 1. What must work at Check 2

The proposal lists: **book add, edit, delete and upload; user and admin roles; history add, delete and clear; reader and admin pages.**

> **Demo:** An admin adds a book. A user reads it page by page.

| Card | Owner |
|---|---|
| Connect admin Book CRUD to FileManager | Liem |
| Validated TXT/PDF upload storage | Liem |
| `History::addOrUpdate()` and `updatePage()` | An |
| `History::remove()` | An |
| `History::clear()` | An |
| Admin book form, connect reader and admin pages | Rin |
| TXT/PDF reader templates and routes | Rin |

**Meas has no Check 2 card of their own, but Check 2 needs Meas's file saving, safe file copy, admin check and sessions.**

## 2. Check 1 comes first

Check 2 is built on Check 1. These still block it:

| Blocker | Owner | Needed for |
|---|---|---|
| `Library` has conflict markers and bugs; no `getAllBooks()` | Liem | Every book feature |
| `Admin.h` does not compile (it is left out of the build) | Meas | Admin work |
| `FileManager` is not written | Meas | Anything that must survive a restart |
| Real accounts and sessions are not written | Meas | Real admin and reader sign-in |
| History insertion has a bug; no History test | An | All 3 History cards |

The fixes for `Library`, `Admin` and History insertion are in the **Check 1 team guide** (appendices A, B and C).

**Rin's Check 1 pages are on `main`**, with **temporary** books and accounts. Get them:

```powershell
git switch main
```

```powershell
git pull --ff-only
```

If either command fails, stop and ask for help. Do not delete or reset your work.

## 3. How Check 2 works

### An admin adds a book

```mermaid
flowchart TD
    A["Admin form<br/>(Rin)"] --> R["AdminRoutes<br/>check admin (Rin + Meas)"]
    R --> V["Check the upload<br/>(Liem)"]
    V --> C["Copy the file safely<br/>(Meas)"]
    C --> L["Library::addBook<br/>(Liem)"]
    L --> S["Save books.txt<br/>(Meas)"]
    S --> P["Dashboard<br/>(Rin)"]
```

If a step fails, show an error and **leave no half-made book**: no list record without a file. If saving `books.txt` fails, remove the new book and its copied file.

### A user reads it

```mermaid
flowchart TD
    U["/reader/12?page=2<br/>(Rin)"] --> S["Who is signed in?<br/>(Meas)"]
    S --> B["findBook<br/>(Liem)"]
    B --> T["Read file, cut pages<br/>(Meas + Liem)"]
    T --> H["History add or update<br/>(An)"]
    H --> F["Save history file<br/>(Meas)"]
    F --> W["reader.html<br/>(Rin)"]
```

For a PDF, the page shows the file in a frame. Only signed-in users may get the file.

## 4. Agree these first (one team meeting)

Function names marked **new** are **suggestions**. Agree them before writing code.

| Owner | Function | Job |
|---|---|---|
| Liem | `addBook`, `findBook`, `updateBook`, `deleteBook` | Exist in the code |
| Liem | `vector<Book> getAllBooks() const` | List for pages (agreed at Check 1) |
| Liem | `int nextId() const` **new** | Highest ID + 1 |
| Liem | `string checkUpload(fileName, content, error)` **new** | `"txt"`, `"pdf"` or `""` |
| Liem | `vector<string> splitPages(text, pageSize)` **new** | TXT pages |
| Meas | `bool saveBooks(path, library)` **new** | Save the catalog |
| Meas | `bool saveBookFile(bookId, type, content, savedPath)` **new** | Copy into `data/books/` safely |
| Meas | `bool readBookFile(book, content)` **new** | Read one book file |
| Meas | `bool removeBookFile(book)` **new** | Delete a book file |
| Meas | `bool saveHistory(userId, history)`, `bool loadHistory(userId, history)` **new** | One file per user |
| An | `addOrUpdate`, `updatePage`, `removeBook` | In the code (the card says `remove()`) |
| An | `void clear()`, `int getSavedPage(bookId) const` **new** | Clear all; saved page or 0 |

| Question | Suggestion |
|---|---|
| History uses a **text** book ID; `Book` uses a **number** | Keep text in History and use `to_string(id)`, or change History to `int`. Choose one |
| A book is read again: where does it go? | The current code keeps its place and changes the page. The Python demo moves it to newest. **Choose one rule** |
| How big is a TXT page? | 1600 **bytes** (Khmer letters use 3 bytes each) |
| How do we get a PDF's page count in C++? | Not decided. For example, the admin types it. Ask your teacher |
| Maximum upload size | 5 MB |
| A book is deleted: what about history and playlists? | Remove it from every user's saved lists, or skip missing books when showing them. `Playlist` itself is Check 3 |

## 5. Liem: books and uploads (2 cards)

**Files:** `models/Book.*`, `ds/Library.*`. Meas owns `FileManager`; Rin owns the routes. **Call their functions; do not write them yourself.**

### Card: Validated TXT/PDF upload storage

**Done when:** a TXT and a PDF can be stored; wrong types and tricks in the path fail **without a broken book record**.

1. Check the file: type, not empty, size, and real content. Appendix B has a tested example.
2. Check title, author, category and year.
3. Get a new ID. Make the file name **from the ID only**.
4. Ask Meas's function to copy the file. **Add the book only if the copy works.**
5. Count TXT pages with `splitPages` and store that in `totalPages`.

### Card: Connect admin Book CRUD to FileManager

**Done when:** admin add, edit and delete **survive a restart**; a failed save is reported; Rin has your function names and results.

1. Add, edit and delete through `Library` and return success or failure.
2. After a successful change, the books are saved with Meas's function. If saving fails, say so, and do not leave memory and the file different.
3. Edit keeps the **same ID**. A new file is optional.
4. Delete also handles the book file and saved lists (section 4).

**Tell the teacher:** "I check the upload before anything is saved. The file name comes from the book ID, so a user's file name cannot reach other folders. The Library list changes first, then we save it. If something fails, we undo it and show an error."

**Practise:** Why not use the user's file name? Why is checking `.pdf` in the name not enough?

## 6. An: History (3 cards)

**Files:** `ds/History.*`, `tests/test_history.cpp`. History **does not use Crow and does not save files**. A route calls History, then Meas's save function.

| Card | Done when | Now |
|---|---|---|
| `addOrUpdate()` and `updatePage()` | Repeat visits follow the agreed rule; the correct page is saved through FileManager | `addOrUpdate` has a bug; `updatePage` has no body |
| `remove()` | Deleting head, middle, tail, current or the only one is safe **and survives reload** | `removeBook` does not fix `size` or `current` |
| `clear()` | Clears empty and full lists; **other users are not changed** | `clearNodes` exists and does not reset `size` |

**Do:**

1. First apply the **Check 1 guide, Appendix C**.
2. Apply **Appendix A** below.
3. Run the new test, and the Check 1 test again.
4. When Meas's functions are ready, test: change, save, restart, load. **A list test alone does not finish these cards.**

When loading a file, add the **oldest first**, because `addOrUpdate` puts new records at the front.

**Tell the teacher:** "To remove, I find the node, connect the node before and after it, move `head`, `tail` or `current` if needed, delete it and lower `size`. Clear deletes every node and sets `size` to 0."

**Practise:** What if `current` is the deleted node? Why does each user need their own list?

## 7. Meas: the parts everyone needs

No Check 2 card, but without these the demo fails.

| Need | Done when |
|---|---|
| Admin check (Check 1 card) | A normal user cannot add, edit or delete |
| `saveBooks` and `loadBooks` | Books remain after restart |
| Save a book file safely | The name is built from the ID; a failed write leaves **no broken file** |
| Read a book file | Only files inside `data/books/` |
| History save and load | Each user has one file; order and pages are the same after restart |
| Sessions (Check 1 card) | The reader knows who is signed in |

**Appendix C** is a tested way to replace a file safely. On the Windows compiler used here, do not assume `rename` can replace an existing file.

**Tell the teacher:** "I write a new copy first and swap it in only when writing worked. If it fails, the old file stays."

## 8. Rin: reader and admin pages (2 cards)

**Files:** reader and admin templates, `ReaderRoutes.*`, `AdminRoutes.*`, `pages.css`

**Now:** the C++ dashboard works with temporary books. The reader and admin add, edit and delete say **"Coming soon"**. The Python demo (port 8765) shows how they should behave. The A4-shaped reader page is ready in the templates.

### Card: TXT/PDF reader

**Done when:** a user reads a TXT book page by page and opens a PDF; the page **resumes**; wrong page numbers are handled; a visitor **cannot** get the PDF.

1. `/reader/:id`: signed in only; missing book gives 404.
2. Page: use `?page=`, else the saved page, else 1. Keep it between 1 and the last page.
3. TXT: send `content`, `page`, `total_pages` and the previous and next links.
4. PDF: `/reader/:id/pdf` sends `application/pdf` to signed-in users only. Never put books in `static/`.
5. Save the page in History, then call Meas's save function.

### Card: Admin book form

**Done when:** add, edit and delete work **and stay after restart**; bad input shows an error; a normal user is blocked; a user reads the added book.

1. Read the upload form (`multipart/form-data`). The current form reader handles only small normal forms, so uploads need separate code with a **size limit**.
2. Check the admin role and CSRF token on **every** action.
3. File required for a new book, optional on edit.
4. Pass data to Liem's functions. Show success or error. Redirect after success.

**While waiting:** build both with **temporary** functions in your own files, clearly labelled, as in Check 1. Do not mark the cards Completed yet.

**Tell the teacher:** "My route checks who the user is first. Then it checks the input, calls the team's functions and shows the result. The book files are not public."

## 9. Order of work

| Step | Who | Do this |
|---|---|---|
| 0 | Everyone | Meet: names and questions in section 4; finish Check 1 blockers |
| 1 | An | History operations and tests (needs nobody) |
| 1 | Liem | Upload checks and page cutting, with tests (needs nobody) |
| 1 | Meas | Safe write, book file copy and read |
| 1 | Rin | Reader and form routes with temporary functions |
| 2 | Meas, Liem | Save and load books; add, edit, delete survive restart |
| 2 | Meas, An | Save and load history |
| 3 | Rin + owners | Replace temporary functions with real ones |
| 4 | Everyone | Final test |

Steps with the **same number can happen at the same time**. Use your own branch and a pull request for each part.

## 10. Final team test

| # | Test | Expected |
|---|---|---|
| 1 | Clean build and all list tests | Pass |
| 2 | Admin adds a TXT book and a PDF book | Both appear |
| 3 | Upload an `.exe`, and a fake `.pdf` | Refused; **no new book** |
| 4 | Normal user opens the add form and sends delete | Refused |
| 5 | User reads the TXT book: next, previous, `?page=999` | Correct pages |
| 6 | User opens the PDF; a visitor tries the PDF link | User sees it; visitor cannot |
| 7 | Read to page 2, **restart**, open again | Opens page 2 |
| 8 | **Restart** after add and edit | Changes remain |
| 9 | Delete a book | Gone after restart; no crash from old history |
| 10 | Remove one history record; clear all; check another user | Correct; the other user unchanged |

Test 10 uses the History page, whose full Rin card is **Check 3**. For Check 2, An can show remove and clear with the console test and the saved file.

## 11. Team meeting script

1. "Check 2's demo: an admin adds a book and a user reads it page by page."
2. "First we finish what blocks us from Check 1." (section 2)
3. "This is how adding and reading connect." (section 3)
4. "We choose the function names and answers today." (section 4)
5. Each member explains their section **in their own words**.
6. Set a date for each step. Check 3 is **4 December**.

---

## Appendix A: An, History operations

**A1.** In `History.h`, add inside `public:`:

```cpp
void clear();
int getSavedPage(string BID) const;

// A copy would delete the same nodes twice.
History(const History&) = delete;
History& operator=(const History&) = delete;
```

**A2.** In `History.cpp`, **replace** the old `removeBook`, and add the other three:

```cpp
bool History::updatePage(string BID, int Lpage){
    if (Lpage < 1) return false;          // pages start at 1
    for (Node* n = head; n != nullptr; n = n->next) {
        if (n->getbookid() == BID) {
            n->lastPage = Lpage;
            return true;
        }
    }
    return false;                         // this book is not in the history
}

bool History::removeBook(string BID){
    Node* cur = head;
    while (cur != nullptr && cur->getbookid() != BID) {
        cur = cur->next;
    }
    if (cur == nullptr) return false;     // empty list, or not found

    if (cur->prev != nullptr) cur->prev->next = cur->next;
    else head = cur->next;                // removing the first node

    if (cur->next != nullptr) cur->next->prev = cur->prev;
    else tail = cur->prev;                // removing the last node

    // "current" must never point to a deleted node.
    if (current == cur) current = cur->next != nullptr ? cur->next : cur->prev;

    delete cur;
    size--;
    return true;
}

// Delete every record. The list can be used again afterwards.
void History::clear(){
    clearNodes();   // frees the nodes and resets head, tail and current
    size = 0;
}

// The saved page of a book, or 0 if the user has not read it.
int History::getSavedPage(string BID) const{
    for (Node* n = head; n != nullptr; n = n->next) {
        if (n->getbookid() == BID) return n->lastPage;
    }
    return 0;
}
```

**Test:** save as `tests/test_history_ops.cpp`:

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

// Reads both ways, so a broken prev or next link is found.
bool listIs(History& history, const string& expected) {
    string forward, backward;
    int count = 0;
    for (Node* n = history.head; n != nullptr; n = n->next) { forward += n->getbookid(); count++; }
    for (Node* n = history.tail; n != nullptr; n = n->prev) backward = n->getbookid() + backward;
    return forward == expected && backward == expected && history.size == count;
}

int main() {
    History a(0);
    check(!a.removeBook("1") && a.getSavedPage("1") == 0, "empty history is safe");
    a.clear();
    check(listIs(a, ""), "clear an empty history");

    for (const string id : {"1", "2", "3", "4", "5"}) a.addOrUpdate(id, 1);
    check(listIs(a, "54321"), "newest first");
    check(a.updatePage("3", 9) && a.getSavedPage("3") == 9, "update page");
    check(!a.updatePage("3", 0) && a.getSavedPage("3") == 9, "page 0 refused");
    check(!a.updatePage("99", 2), "missing book not updated");

    check(a.removeBook("5") && listIs(a, "4321"), "remove first (it was current)");
    check(a.current != nullptr && a.current->getbookid() == "4", "current moved safely");
    check(a.removeBook("1") && listIs(a, "432"), "remove last");
    check(a.removeBook("3") && listIs(a, "42"), "remove middle");
    check(!a.removeBook("99") && listIs(a, "42"), "remove missing");
    a.removeBook("4");
    a.removeBook("2");
    check(listIs(a, "") && a.current == nullptr, "remove the only one");
    check(a.addOrUpdate("7", 2) && listIs(a, "7"), "add after removing all");

    History b(0);
    b.addOrUpdate("8", 3);
    a.clear();
    check(listIs(a, "") && listIs(b, "8"), "clear does not touch another user's history");
    check(a.addOrUpdate("1", 1) && listIs(a, "1"), "add after clear");
    return failed;
}
```

```powershell
g++ -std=c++17 -I jolmerl_backend/src jolmerl_backend/tests/test_history_ops.cpp jolmerl_backend/src/ds/History.cpp -o test_history_ops.exe; if ($?) { .\test_history_ops.exe }
```

## Appendix B: Liem, upload checks and pages

Put these where your team agrees. They need `<cctype>`, `<string>`, `<vector>` and `using namespace std;`. `bookFilePath` is a naming rule to share with Meas.

```cpp
const size_t maxUploadBytes = 5 * 1024 * 1024; // 5 MB

// "txt" or "pdf" if the upload is allowed. Otherwise "" and a message in error.
string checkUpload(const string& fileName, const string& content, string& error) {
    const size_t dot = fileName.find_last_of('.');
    string type = dot == string::npos ? "" : fileName.substr(dot + 1);
    for (char& ch : type) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));

    if (type != "txt" && type != "pdf") error = "Choose a TXT or PDF file.";
    else if (content.empty()) error = "The file is empty.";
    else if (content.size() > maxUploadBytes) error = "The file is larger than 5 MB.";
    // A real PDF starts with %PDF-. The name alone proves nothing.
    else if (type == "pdf" && content.compare(0, 5, "%PDF-") != 0) error = "This is not a PDF file.";
    else if (type == "txt" && content.find('\0') != string::npos) error = "This is not a text file.";
    else return type;
    return "";
}

// Build the saved name from the book ID only, never from the user's file name.
string bookFilePath(int bookId, const string& type) {
    return "data/books/" + to_string(bookId) + "." + type;
}

// Cut a TXT book into pages, at a line or space when possible.
vector<string> splitPages(const string& text, size_t pageSize = 1600) {
    vector<string> pages;
    size_t start = 0;
    while (pageSize > 0 && text.size() - start > pageSize) {
        size_t cut = text.rfind('\n', start + pageSize);
        if (cut == string::npos || cut < start + pageSize / 2) cut = text.rfind(' ', start + pageSize);
        if (cut == string::npos || cut < start + pageSize / 2) {
            cut = start + pageSize;
            // Do not cut inside one letter: Khmer letters use 3 bytes in UTF-8.
            while (cut > start + 1 && (static_cast<unsigned char>(text[cut]) & 0xC0) == 0x80) cut--;
        }
        pages.push_back(text.substr(start, cut - start));
        start = cut;
        while (start < text.size() && (text[start] == ' ' || text[start] == '\n')) start++;
    }
    if (start < text.size() || pages.empty()) pages.push_back(text.substr(start));
    return pages;
}
```

Tested: right and wrong types, a fake PDF, empty and too-large files, a binary "TXT", long text, and Khmer letters without spaces. The PDF check only looks at the start of the file; **it does not prove the PDF can be opened**.

## Appendix C: Meas, replace a file safely

It needs `<filesystem>`, `<fstream>`, `<string>`, `<system_error>`, `using namespace std;` and `namespace fs = std::filesystem;`.

```cpp
// Write a new copy first, then swap it in. A failed write keeps the old file.
bool writeFileSafely(const string& path, const string& content) {
    const string temporary = path + ".tmp";
    const string backup = path + ".bak";
    {
        ofstream file(temporary, ios::binary); // binary keeps PDF bytes unchanged
        if (!file) return false;
        file.write(content.data(), static_cast<streamsize>(content.size()));
        file.close();
        if (!file) return false;
    }
    error_code error;
    const bool hadOld = fs::exists(path);
    if (hadOld) {
        // On this Windows compiler, rename may not replace a file, so move the old one aside.
        fs::remove(backup, error);
        fs::rename(path, backup, error);
        if (error) return false;
    }
    fs::rename(temporary, path, error);
    if (error) {
        if (hadOld) fs::rename(backup, path, error); // put the old file back
        return false;
    }
    if (hadOld) fs::remove(backup, error);
    return true;
}
```

Tested on this Windows compiler: new file, replace, PDF bytes unchanged, and a reported failure. **Limit:** if the computer stops exactly between the two renames, the old copy is left as `.bak`. It also assumes only one write to a file happens at a time.
