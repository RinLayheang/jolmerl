# JolMerl: Check 2 presentation and demo script

**Time:** about 10 to 12 minutes. This is an estimate, so practise once with a timer.

**Before you speak:** each member reads their own part and checks that they understand it. If you cannot answer a question, say: *"I have not studied that part enough yet. I will check it."* Do not guess.

## 1. Presentation flow

| Step | Part | Speaker | Time |
|---|---|---|---|
| A | Opening | Layheang | 30 sec |
| B | Report: plan, result, problem | Layheang | 2 min |
| C | Live demo: Check 1, then Check 2 | Layheang uses the computer | 4 min |
| D | Each member explains their own part | Sievthing, Sokrachana, Sokpisey, Layheang | 3 to 4 min |
| E | Open items, next steps, questions | Layheang | 1 min |

## 2. Before class

| Check | Done |
|---|---|
| Build the latest code (command below) | ☐ |
| Use a new, empty demo data folder | ☐ |
| Have the two demo files ready: `doc\demo-files\jolmerl-demo-book.txt` and `jolmerl_frontend\mockups\demo-sample.pdf` (3 pages) | ☐ |
| Choose a new username (3 to 24 letters, numbers or _) and a made-up password of 8 or more characters. Never use a real password | ☐ |
| Practise the whole demo once, choosing the files by hand. Then use another empty data folder for class | ☐ |
| Open the Week 2 report PDF. Its screenshots are the backup if the demo fails | ☐ |

Run these in PowerShell from the project folder, one at a time:

```
cmake --build jolmerl_backend/build --target jolmerl_backend
$env:JOLMERL_DATA_DIR = "$env:TEMP\jolmerl-class"
.\jolmerl_backend\build\jolmerl_backend.exe
```

Website: `http://127.0.0.1:8080/` · **Restart** = press Ctrl+C, then run the last command again in the same window. A restart signs everyone out. Accounts, books and reading pages stay saved.

## 3. Script: opening and report

### A. Opening (Layheang)

> "Hello teacher. We are the JolMerl team: Layheang, Sievthing, Sokrachana and Sokpisey. JolMerl is an e-library written in C++. The web server uses Crow, and we use our own doubly linked lists for books and reading history. Today we show our progress for Check 2, and also the Check 1 demo."

### B. Report (Layheang)

**Show:** Week 2 report, section 1.

> "For Check 2, our proposal planned book create, read, update and delete, file upload, user and admin roles, reading history, and the reader and admin pages. The demo is: an admin adds a book, and a user reads it page by page. In our tests, this demo works with a TXT book and a PDF book. History is not fully finished."

> "Most backend code reached GitHub on 30 November. A large part of the code was added during integration, when we joined our parts together. Each member still needs to review their own part."

**Show:** section 5, then the backend diagram in Appendix B.

> "Our main problem was that not all members knew the work flow, the task order and the system algorithm logic. This diagram shows who owns each part and how the parts connect. Before our next tasks, we will go through it together."

## 4. Script: live demo

### C1. Check 1: log in, and the account survives a restart

| # | Do | Say | You should see |
|---|---|---|---|
| 1 | Open the website, choose **Sign in**, then **Create an account** | "First, I register a new user." | The Discover page; **Log out** in the sidebar |
| 2 | Restart the server | "Now I stop the server and start it again." | The server starts |
| 3 | Refresh, then sign in as the new user | "The account was saved in a file, so I can still sign in." | Signed in |
| 4 | Type `/admin` after the website address | "A normal user cannot open the admin page." | **Not allowed** |
| 5 | Log out. On the sign-in page, open **Demo sign-in details** and sign in as admin | "Now I sign in as the admin." | **Manage catalog** |

### C2. Check 2: admin adds a book, user reads it page by page

| # | Do | Say | You should see |
|---|---|---|---|
| 6 | **Add book**. Type a title, author and category. Choose the TXT file. **Save book** | "The admin uploads a TXT book. The program counts its pages." | **Book saved**, and the book in the list |
| 7 | Add another book with the PDF file. Type **3** for the number of pages | "For a PDF, the admin types the number of pages. The program cannot count them yet." | **Book saved** |
| 8 | Log out. Sign in as the new user. Open the TXT book, then **Read** | "Now a normal user reads the book." | Page 1 |
| 9 | **Next page** two times, then **Previous page**, then **Next page** | "The user moves page by page." | Page 3 |
| 10 | Restart the server. Sign in again. Open the same book, then **Continue reading** | "After a restart, it opens at the saved page." | Page 3 |
| 11 | Open the PDF book, **Read**, then **Next page** | "PDF books also show on the page." | PDF page 2 |

**Do not click** "Write a Book" or "Published stories". They show "Coming soon". The History and Playlist pages are also not ready.

**If something fails:** say *"The live demo has a problem. These screenshots are from our test on 1 December."* Show Appendix A. Do not say it worked just now.

## 5. Script: each member's part

### D1. Book and Library (Sievthing)

> "My part is the Book class and the Library. A Book keeps information such as the ID, title and author. The Library is a doubly linked list of books. Each node points to the previous and the next book. When we add a book, the Library checks that the ID is not used, then adds it at the tail. It can also find, update and delete a book. When it deletes one, it connects the two neighbours."

> "Some of this code was changed during integration, including delete and the book count."

| Teacher may ask | Short answer |
|---|---|
| Why a doubly linked list? | Each node knows both neighbours, so we can move both ways and reconnect them when we delete a node |
| How long does find take? | O(n), because we check the books one by one |
| What if you delete the first or last book? | We also move `head` or `tail` |

### D2. History (Sokrachana)

> "My part is the reading history. It is also a doubly linked list, and each user has their own list. A record keeps the book ID and the last page. When a user reads a new book, we add it at the head. If the book is already in the list, we only change the page. We can also delete one record or clear the list."

> "Some functions, such as clear and update page, were added during integration. The Remove and Clear buttons are planned for Check 3."

| Teacher may ask | Short answer |
|---|---|
| Does a book read again move to the front? | No. Today it keeps its place. Our team has not agreed on the final rule |
| What happens when you delete a record? | We connect the record before it to the record after it, move `head`, `tail` or `current` if needed, free it and lower the size |
| What does clear do? | It frees every node, then sets the pointers to empty and the size to 0 |

### D3. Accounts and file storage (Sokpisey)

> "My part is users, saving files, sessions and the build. We have a User class and an Admin class. We do not save the real password. We save a password hash. Books, users and history are saved in text files, so they stay after a restart. A session remembers who is signed in."

> "Much of this code was added during integration. The account code builds on Windows only."

| Teacher may ask | Short answer |
|---|---|
| How is the password protected? | PBKDF2 with SHA-256 and 600,000 rounds |
| Why are users signed out after a restart? | Sessions are kept only in memory |
| What if the text has the `\|` symbol, which separates fields? | FileManager escapes it before saving and changes it back when loading |
| What if saving fails? | We write a temporary file first, to protect the old file. The page shows an error |

### D4. Web pages and routes (Layheang)

> "My part is the web pages and the Crow routes. The browser sends a request to a route. The route checks the user and the input. Then it calls the Library, accounts or History through one file, TeamApi.cpp. At the end, it fills an HTML template and sends the page back. I made the sign-in pages, book pages, reader and admin pages."

| Teacher may ask | Short answer |
|---|---|
| How do you stop a normal user from adding a book? | The admin routes check the signed-in user. If the user is not an admin, they refuse the request |
| What protects your forms? | Each form sends a token that must match the token in the browser's cookie |
| How is the page chosen in the reader? | The page in the address first, then the saved page, then page 1. It stays between 1 and the last page |

## 6. Script: closing (Layheang)

> "To finish: History still has two open items. We have not agreed what happens when a book is read again, and we have not tested clear, save and restart together. For Check 3, we plan previous and next book, resume, the playlist, and the History and Playlist pages. Our next step is for every member to build, test and explain their own part. Thank you. Do you have any questions?"
