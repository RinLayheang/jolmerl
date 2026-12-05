# JolMerl: Check 2 progress report

**Date:** 1 December 2026 · **Code:** GitHub `main` at `4a5312c` · **Proposal date for Check 2:** 27 November · **Check 3:** 4 December

**Diagrams in this report:** our team had problems because not all members knew the work flow, task order and system algorithm logic. After the demo screenshots, we explain this with **2 diagrams**: (1) the system backend and (2) reading a book step by step.

## Proposal plan

| Tasks done (planned) | Demo (planned) |
|---|---|
| Book CRUD and upload; user/admin roles; history add, delete, clear; reader and admin pages | Admin adds a book; user reads it page by page |

## Tasks

✅ code passed our tests · 🟡 works partly, or needs another check. A ✅ does not mean the Notion card is Completed.

| Planned item | Owner | Status | What works, and what is open |
|---|---|---|---|
| Book CRUD and upload | Liem (pages: Layheang) | ✅ | Add, read, edit, delete; TXT/PDF upload up to 5 MB; failed saves are reported |
| User/admin roles | Sokpisey (route checks: Layheang) | ✅ | A normal user cannot add, edit or delete |
| History add, delete, clear | An | 🟡 | **Add** works on the website and is saved. **Delete** and **clear** pass list tests. On the website, records are deleted only when a book is deleted. Remove and Clear buttons are Check 3 |
| Reader and admin pages | Layheang | ✅ | TXT and PDF show on screen; page buttons and admin pages work |

## Demo: admin adds a book; user reads it page by page

**Result: ✅ passed in our automated tests and in the app's built-in browser.** TXT resumed at page 3 after a restart. A PDF showed on screen and moved to page 2. A test script attached the TXT file and uploaded the PDF.

1. Log in as admin and add a TXT book.
2. Log out, log in as a user and open the book.
3. Use Next and Previous page.
4. Stop and start the server, then open the book again. It opens at the saved page.

## Tests run on 1 December

| Test | Result |
|---|---|
| Fresh build | No warnings |
| Console tests | 4 of 4 passed |
| Check 2 website checks | 79 of 79 passed |
| Failed-save checks | 8 of 8 passed |
| Restart checks | 23 of 23 passed |
| Demo in the app's built-in browser, TXT and PDF | Passed |

Tests ran on one computer with temporary data. The website test scripts are not in the repository. All 7 Check 2 cards are still **To do** in Notion. Each member must review and be able to explain their part.

## Still open

| Open item | Who |
|---|---|
| Practise the demo by choosing the TXT and PDF files by hand | Layheang |
| "Write a Book" and "Published stories" open a "Coming soon" page. Do not click them in the demo | Layheang |
| Choose the rule: when a book is read again, does it move to newest? (Today it keeps its place) | An and team |
| Clear history, save and restart are not tested together | An, Layheang |
| Review the upload checks, now in `routes/TeamApi.cpp`. The admin types the PDF page count | Liem |
| Agree what deleting a book does to playlists | Team |
| Do not merge `admin_pisey` yet: it conflicts with `main` and does not compile | Sokpisey |

<div style="break-before:page"></div>

## Demo screenshots

Taken on 1 December 2026 in the app's built-in browser, on a temporary copy of `main` with made-up test data (test server port 8791). A test script attached the TXT file and uploaded the PDF.

<div class="shots">
<figure><img src="assets/demo/check1-user-refused.jpg" alt="Check 1: a normal user, signed in again after a restart, is refused on the admin page"><figcaption>1. Check 1: a normal user, signed in again after a restart, is refused on the admin page</figcaption></figure>
<figure><img src="assets/demo/check1-admin-dashboard.jpg" alt="Check 1: the admin signs in and sees the dashboard"><figcaption>2. Check 1: the admin signs in and sees the dashboard</figcaption></figure>
<figure><img src="assets/demo/check2-admin-book-saved.jpg" alt="Check 2: the admin adds a book (&quot;Book saved&quot;)"><figcaption>3. Check 2: the admin adds a book ("Book saved")</figcaption></figure>
<figure><img src="assets/demo/check2-user-reads-txt.jpg" alt="Check 2: a user reads the new TXT book"><figcaption>4. Check 2: a user reads the new TXT book</figcaption></figure>
<figure><img src="assets/demo/check2-pdf-page1.jpg" alt="Check 2: a PDF book on screen, page 1"><figcaption>5. Check 2: a PDF book on screen, page 1</figcaption></figure>
<figure><img src="assets/demo/check2-pdf-page2.jpg" alt="Check 2: the same PDF after Next, page 2"><figcaption>6. Check 2: the same PDF after Next, page 2</figcaption></figure>
</div>

<div style="break-before:page"></div>

## Problem we faced while working

**Not all members knew:**

1. **The work flow:** how one member's code connects to another's.
2. **The task order:** which task must be finished before another can start.
3. **The system algorithm logic:** the steps the program follows, for example when adding or reading a book.

**What we will do:** use the diagrams on the next pages. Before coding the next tasks, we meet and walk through them. Each member explains their own boxes: **what comes in, what the code does, and what goes out to the next member.**

**Task order for Check 2:** (1) Book and Library, History insert, files and accounts, server and pages → (2) upload checks and History add, update, delete, clear → (3) book CRUD with saving → (4) admin pages and reader → (5) team demo test.

**Add a book:** admin check → check the form and the TXT/PDF file → new ID → save the book file → add to Library → save `books.txt` (if it fails, undo).

**Delete a book:** admin check → delete from Library → save `books.txt` (if it fails, put the book back) → remove the book file → remove it from every user's history.

**Reading problems:** if the file cannot be read, an error page is shown. If the history cannot be saved, the page still opens and shows a warning.

Diagram 1 uses our earlier backend diagram design, with its status updated to the current code.

<div>

### Diagram 1. System backend diagram

<img class="wide" src="assets/jolmerl-backend-diagram-current.svg" alt="JolMerl backend diagram: owners, connections and status">

</div>

<div class="diagram-page">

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

### Doubly linked list logic (History, 🟧 An)

Each record has `prev` and `next`. The list has `head`, `tail` and `current`.

| Operation | Steps |
|---|---|
| **Add or update** | Look from `head` to the end. Found: change the saved page. Not found: make a new record and put it at `head` (empty list: it is also `tail`) |
| **Delete one** | Find the record. Connect the record before to the record after. Move `head`, `tail` or `current` if needed. Free it and lower the size |
| **Clear** | Free every record. Set `head`, `tail`, `current` to empty and size to 0 |

The `Library` (🟩 Liem) is also a doubly linked list: **add** checks for the same ID, then adds at `tail`; **delete** finds the book first, then reconnects its neighbours.
