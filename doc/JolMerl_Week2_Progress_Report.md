# JolMerl C++ Term Project

<p class="subtitle">Week 2 Progress Report</p>
<p class="date">Report date: 1 December 2026 · Period: 23 November to 1 December · Code: GitHub <code>main</code> at <code>4a5312c</code></p>

## 1. Summary

✅ passed our tests · 🟡 works partly, or needs another check · ❌ not done

| Check (proposal date) | Demo | Result on 1 December |
|---|---|---|
| Check 1 (20 November) | Log in as user and admin; account survives a restart | ✅ Passed |
| Check 2 (27 November) | Admin adds a book; user reads it page by page | ✅ Demo passed with TXT and PDF. 🟡 History has open items |

Most backend code reached GitHub on **30 November**. A large part of the code was added during integration, when the team's parts were joined together. The members who own those parts still have to review it.

## 2. Objectives

| Tasks planned (proposal, Check 2) | Demo planned |
|---|---|
| Book CRUD and upload; user/admin roles; history add, delete, clear; reader and admin pages | Admin adds a book; user reads it page by page |

We also had to finish the remaining **Check 1** work that Check 2 depends on.

## 3. Work Completed

The status shows **what the system can do**, not who typed the code.

| Planned item | Owner | Status | What works, and what is open |
|---|---|---|---|
| Book CRUD and upload | Sievthing (pages: Layheang) | ✅ | Add, read, edit, delete; TXT/PDF upload up to 5 MB; failed saves are reported |
| User/admin roles | Sokpisey (route checks: Layheang) | ✅ | A normal user is refused on admin pages and actions |
| History add, delete, clear | Sokrachana | 🟡 | Add works on the website and is saved. Delete and clear pass list tests. Remove and Clear buttons are Check 3 |
| Reader and admin pages | Layheang | ✅ | TXT and PDF show on screen; Next and Previous work; admin pages work |

Below, each part explains **how its functions work**. Under each table, **Own commits** is the member's own work in GitHub, and **Added during integration** was added while joining the team's parts together.

### 3.1 Book and Library (Sievthing)

A `Book` stores one book's ID, title, author, category, file, pages and poster. `Library` is a **doubly linked list** of books with `head` and `tail`.

| Function | How it works |
|---|---|
| `addBook` | Checks every node for the same ID. If the ID is new, it makes a node and links it after `tail` |
| `findBook` | Starts at `head` and checks one book at a time. Returns the book, or nothing if not found |
| `updateBook` | Finds the node by ID, then changes the book's information |
| `deleteBook` | Finds the node, links the book before it to the book after it, moves `head` or `tail` if needed, then frees it |
| `getAllBooks` | Walks from `head` to `tail` and copies each book, for the web pages and saving |
| `checkUpload` | Accepts only TXT or PDF, not empty, up to 5 MB. A PDF must start with `%PDF-`. This function is in `routes/TeamApi.cpp` |

**Own commits:** `Book`; `Library` add, find, update and delete; removed Git conflict markers; blocked unsafe copying; input checks. **Added during integration:** rewrote `deleteBook`; book count; `getAllBooks`; upload checks; Library test. **Open:** review the upload checks.

### 3.2 History (Sokrachana)

Each user has one `History`, a **doubly linked list**. Each node keeps a book ID and the last page. The list has `head`, `tail` and `current`.

| Function | How it works |
|---|---|
| `addOrUpdate` | Looks for the book ID. Found: changes only the page, and the node keeps its place. Not found: makes a node and puts it at `head` |
| `getSavedPage` | Looks for the book ID and returns its page, or 0 if the user has not read it |
| `updatePage` | Changes the page of a book already in the list. Pages start at 1 |
| `removeBook` | Finds the node, reconnects its neighbours, moves `head`, `tail` or `current` if needed, then frees it. The website uses it when an admin deletes a book |
| `clear` | Frees every node and sets the size to 0. It passes list tests; the website button is Check 3 |
| `search` | Returns true if the book is in the list |

**Own commits:** node creation, insert and remove; later changed the constructor and fixed insert and remove. **Added during integration:** `updatePage`, `getSavedPage`, `clear`, `search`, blocked copying, tests, saved reading positions. **Open:** agree if a book read again moves to the front; test clear, save and restart together.

### 3.3 Users, Storage and Sessions (Sokpisey)

`User` is an account. `Admin` **inherits** from `User`, and its `isAdmin` returns true.

| Function | How it works |
|---|---|
| `registerUser` | Checks the username (3 to 24 small letters, numbers or _) and password (8 to 128 characters), refuses a taken name, makes a password hash and saves `users.txt`. A new account is always a normal user |
| `verifyLogin` | Finds the username, then checks the typed password against the saved hash. The real password is not saved |
| Sessions: `create`, `findUserId`, `destroy` | Login makes a random token, which the browser keeps. The server uses it to know the user. Logout removes it. A restart removes all sessions |
| Admin check | Admin pages ask if the signed-in user is an admin. If not, the request is refused |
| `FileManager`: save and load | Writes each record as one line, with fields separated by `\|`. Special characters are escaped. Users, books and history load back after a restart |
| `writeFileSafely` | Writes a temporary file first, then replaces the old file. If replacing fails, it tries to put the old file back |

**Own commits:** `User` model. **Added during integration:** updated `User` and `Admin`, text helpers, `FileManager`, password hashing, register, login, sessions, admin checks, build settings, tests. **Open:** build on Sokpisey's own computer. Account code builds on **Windows only**.

### 3.4 Frontend and Crow Integration (Layheang)

A **route** receives a request from the browser, checks it, calls the team's code and returns an HTML page.

| Feature | How it works |
|---|---|
| Home, search and details | Gets books from the `Library`, filters by title, author or category, and shows them, newest first |
| Register, login, logout | Reads the form, calls the account functions, then creates or removes the session |
| Reader | Checks sign-in, finds the book and reads its file. Page: the address first, then the saved page, then 1. It saves the page in History and shows the TXT page or PDF |
| Admin add and edit | Checks the admin role, form token, text fields and file. Saves the file, updates the `Library` and `books.txt`. If saving fails, it undoes the change |
| Admin delete | Removes the book from the `Library`, saves `books.txt`, then removes its file and history records |

**Done:** these pages, the mobile menu, guides and design documents, and the connection to the team's code. **Python demo only:** profile, writing and upload screens, not connected to C++. **Open:** the "Write a Book" and "Published stories" links open a "Coming soon" page.

## 4. Integration and Collaboration

**Browser → Crow routes → Library, accounts and History → FileManager → text files**

The routes call the team's code through `routes/TeamApi.cpp`. On 30 November the branches were merged. Sokrachana's History change and the integration changed the same file, so we combined them and kept Sokrachana's constructor and remove function.

| Test on 1 December | Result |
|---|---|
| Fresh build and 4 console tests | ✅ No warnings; 4 of 4 passed |
| Website checks | ✅ Check 1: 49 of 49 · Check 2: 79 of 79 |
| Restart and failed-save checks | ✅ 23 of 23 · 8 of 8 |
| Check 1 demo in the browser | ✅ Register, restart, log in; normal user refused on the admin page; admin dashboard opens |
| Check 2 demo in the browser | ✅ Add a TXT book, read pages, restart, resume at page 3; a PDF shows and moves to page 2. A test script attached the TXT file and uploaded the PDF |

Tests ran on one computer with temporary data. The website test scripts are not in the repository, and GitHub has no automatic tests.

## 5. Challenges and Resolutions

### Problem we faced while working

**Not all members knew:**

1. **The work flow:** how one member's code connects to another's.
2. **The task order:** which task must be finished before another can start.
3. **The system algorithm logic:** the steps the program follows, for example when adding or reading a book.

**What we will do:** use the 2 diagrams in Appendix B. Before coding the next tasks, we meet and walk through them. Each member explains their own boxes: **what comes in, what the code does, and what goes out to the next member.**

**Task order for Check 2:** (1) Book and Library, History insert, files and accounts, server and pages → (2) upload checks and History add, update, delete, clear → (3) book CRUD with saving → (4) admin pages and reader → (5) team demo test.

**Add a book:** admin check → check the form and the TXT/PDF file → new ID → save the book file → add to Library → save `books.txt` (if it fails, undo).

**Delete a book:** admin check → delete from Library → save `books.txt` (if it fails, put the book back) → remove the book file → remove it from every user's history.

**Read a book:** shown step by step in Appendix B, Diagram 2.

### Other challenges

| Challenge | What happened / what we did |
|---|---|
| Most backend code reached GitHub on one day (30 November) | Integrated, built and tested it together |
| Merged code did not compile | Fixed during integration, then rebuilt and tested |
| Two changes to the same History file | Combined them and ran all tests again |

## 6. Status and Next Steps

| Check (proposal date) | Status | Next |
|---|---|---|
| Check 1 (20 November) | ✅ Demo passes | Confirm route and function names |
| Check 2 (27 November) | 🟡 Demo passes | Close the History items |
| Check 3 (4 December) | ❌ `Playlist` not written | Previous/next book, resume page, playlist, history and playlist pages, bug fixes |
| Final (12 December) | ❌ Not finished | Extras, testing, report, final code |

<div style="break-before:page"></div>

## Appendix A: demo screenshots

Taken on 1 December 2026 in the app's built-in browser, on a temporary copy of `main` with made-up test data (test server port 8791). A test script attached the TXT file and uploaded the PDF.

<div class="shots">
<figure><img src="assets/demo/check1-user-refused.jpg" alt="Check 1: a normal user, signed in again after a restart, is refused on the admin page"><figcaption>1. Check 1: a normal user, signed in again after a restart, is refused on the admin page</figcaption></figure>
<figure><img src="assets/demo/check1-admin-dashboard.jpg" alt="Check 1: the admin signs in and sees the dashboard"><figcaption>2. Check 1: the admin signs in and sees the dashboard</figcaption></figure>
<figure><img src="assets/demo/check2-admin-book-saved.jpg" alt="Check 2: the admin adds a book (&quot;Book saved&quot;)"><figcaption>3. Check 2: the admin adds a book ("Book saved")</figcaption></figure>
<figure><img src="assets/demo/check2-user-reads-txt.jpg" alt="Check 2: a user reads the new TXT book"><figcaption>4. Check 2: a user reads the new TXT book</figcaption></figure>
<figure><img src="assets/demo/check2-pdf-page1.jpg" alt="Check 2: a PDF book on screen, page 1"><figcaption>5. Check 2: a PDF book on screen, page 1</figcaption></figure>
<figure><img src="assets/demo/check2-pdf-page2.jpg" alt="Check 2: the same PDF after Next, page 2"><figcaption>6. Check 2: the same PDF after Next, page 2</figcaption></figure>
</div>

<div class="diagram-page">

## Appendix B: diagrams


### Diagram 1. System backend diagram

<img class="wide first" src="assets/jolmerl-backend-diagram-current.svg" alt="JolMerl backend diagram: owners, connections and status">

</div>

<div>

### Diagram 2. Reading a book, step by step

For a TXT book. A PDF book renders `reader_pdf.html`. In the code, the routes make these calls through `routes/TeamApi.cpp`, and the book file is read inside that file.

```mermaid
sequenceDiagram
    actor U as User
    participant R as ReaderRoutes
    participant S as Session
    participant L as Library
    participant H as History
    participant F as FileManager
    participant T as Template
    U->>R: GET /reader/5?page=2
    R->>S: who is this browser?
    S-->>R: user id, or send to /login
    R->>L: findBook(5)
    L-->>R: Book, or 404
    R->>F: read the book file
    F-->>R: text
    R->>H: getSavedPage(5)
    H-->>R: saved page, or 0
    R->>H: addOrUpdate(5, 2)
    R->>F: save history file
    R->>T: render reader.html
    T-->>U: HTML page
```

</div>
