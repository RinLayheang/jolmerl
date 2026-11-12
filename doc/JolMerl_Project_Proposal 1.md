# Project Proposal

## Project Title

JolMerl

## Project Type

- [ ] Game Project
- [x] Resource Management Project

## Team Members

| Team member | Responsibility |
| --- | --- |
| Rin Layheang | HTML/CSS pages and reader |
| Liem Sievthing | Books and CRUD |
| An Sokrachana | History and playlist (DLL) |
| Meas Sokpisey | Server, File I/O, login |

## Project Description

E-Library is an online library built in C++. Users read e-books; admins manage the books.

- Users: browse and read books, resume at the last page, go to the previous or next book, keep a playlist, make a custom book, write and post a book, view or delete history.
- Admins: everything a user can do, plus upload, edit and delete books and create stories.
- Data: everything is saved to files, so nothing is lost when the program closes.

## Project Data

Classes hold the data. Our own doubly linked lists (DLL) store them in memory.

- Book: `id`, `title`, `author`, `category`, `filePath`, `fileType` (txt/pdf), `totalPages`, `postedBy`
- User: `id`, `username`, `password`, `role`, `history`, `playlist` (private, used through methods)
- Admin : User: adds `uploadBook()`, `editBook()`, `deleteBook()`, `createStory()`
- History (DLL): nodes of `bookId` + `lastPage`; add, delete one, clear, back, forward
- Playlist (DLL): nodes of `bookId`; add, remove, next, previous
- Library (DLL): all books; add, find, update, delete

Files: `users.txt`, `books.txt`, `history/<id>.txt`, `playlist/<id>.txt`, and book files (.txt/.pdf) in `books/`. Loaded at start, saved on every change.

## Project Features

List at least 4 core features your project will include.

### 1. Doubly Linked List (DLL)

- Reading history: add books as you read; delete one or clear all.
- Previous / next book: move back and forward like a browser; each book opens at the saved page.
- Playlist: save books and move through them both ways.

### 2. Object-Oriented Programming (OOP)

- Classes: Book, User, Admin, History, Playlist.
- Inheritance: Admin extends User with extra permissions.
- Encapsulation: data is private, used only through methods.

### 3. CRUD Operations

- Create: add books to the library or playlist.
- Read: view books, history and playlist.
- Update: edit book info; update reading page and history.
- Delete: delete a book, one history record or all history.

### 4. File Input/Output (File I/O)

- Save all data to files; load it back into the linked lists at start.
- Write changes to the files after every add, update or delete.
- Upload book content from a .txt or .pdf file.

## Team Contribution Plan

Who is doing what? How will you divide the tasks?

- Rin Layheang: all HTML/CSS pages and the reader screen
- Liem Sievthing: Book and Library classes, book CRUD, upload .txt/.pdf
- An Sokrachana: History and Playlist DLLs, previous/next, resume page
- Meas Sokpisey: Crow server, File I/O, sign up / log in, User and Admin classes
- Everyone: extras (custom book, write and post, stories), testing, report, slides

## Technology

| Part | Choice |
| --- | --- |
| Language | C++17 |
| Data structures | Our own doubly linked lists |
| Storage | Text files on disk |
| Interface | HTML and CSS, served by C++ (Crow) |
| E-books | .txt (paged by C++) and .pdf (shown in browser) |
| Tools | g++, CMake, VS Code, GitHub |

## Additional information

Any diagram, draw to illustrate your project if needed

### System flow

![System flow: load data, sign up or log in, access user or admin features, log out, and save data.](assets/jolmerl-system-flow.png)

### Timeline: a demo at every progress check

| Date | Checkpoint | Tasks done | Demo |
| --- | --- | --- | --- |
| 9 Nov | Proposal | Topic, features, flowchart, roles | Proposal submitted |
| 13 Nov | Topic talk | Slides, page mockups | Flowchart and mockups |
| 20 Nov | Check 1 | Server, file save/load, login; Book and Library classes; History DLL tests; login, dashboard and book list pages | Log in as user and admin; account survives a restart |
| 27 Nov | Check 2 | Book CRUD and upload; user/admin roles; history add, delete, clear; reader and admin pages | Admin adds a book; user reads it page by page |
| 4 Dec | Check 3 | Previous/next, resume page, playlist; history and playlist pages; connect everything, fix bugs | Back/forward, resume page, clear history, playlist |
| 12 Dec | Final | Extras, testing, report, final code | Code and report submitted |
| TBD | Presentation | Slides and full demo | Full walkthrough |
