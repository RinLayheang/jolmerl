# JolMerl full system study guide

For progress checks. It covers **everyone's code**, as it was on 30 November 2026: teammates' files at commit `651f58f`, plus the Check 1 route code that is **not committed yet**.

| Mark | Meaning |
|---|---|
| ✅ WORKS | Used by the website now |
| 🟡 WRITTEN | Code exists, but the website does not use it, or it is unfinished |
| 🔴 BROKEN | Does not compile |
| ⬜ NOT WRITTEN | Only comments. Anything shown for it is a **plan or example** |

**Say these three things honestly:** books and accounts on the website are temporary; nothing is saved to files yet; the website does not use the team's linked lists yet.

## 1. The whole system

```mermaid
flowchart TD
    B["Browser"] -->|"request"| M["main.cpp<br/>server"]
    M --> R["routes/<br/>decide what happens"]
    R --> W["WebUtils<br/>cookies, forms, pages"]
    R --> V["BookView<br/>book data for HTML"]
    R --> T["TeamApi.h<br/>function list"]
    W --> T
    T --> P["TeamApiPreview.cpp<br/>NOW: data in memory"]
    T -.->|planned| C["Book, Library, User, Session"]
    R -.->|planned| H["History, Playlist"]
    C -.-> F["FileManager"]
    H -.-> F
    F -.-> D[("data/ text files")]
    R --> HT["templates/ HTML"]
    HT -->|"finished page"| B
```

Solid arrows work now. Dotted arrows are planned.

**Remember:** request → route → check → get or change data → response (page, redirect or error).

## 2. Every file

Paths are inside `jolmerl_backend/`.

| File | What it holds | Owner | State |
|---|---|---|---|
| `src/main.cpp` | Starts the server, registers routes | Layheang | ✅ |
| `src/routes/BookRoutes.h/.cpp` | Home, search, book details | Layheang | ✅ |
| `src/routes/AuthRoutes.h/.cpp` | Register, login, logout | Layheang | ✅ with temporary accounts |
| `src/routes/AdminRoutes.h/.cpp` | Admin dashboard | Layheang | ✅ dashboard only |
| `src/routes/ReaderRoutes.h/.cpp` | Reading | Layheang | "Coming soon" |
| `src/routes/HistoryRoutes.h/.cpp` | History page | Layheang | "Coming soon" |
| `src/routes/PlaylistRoutes.h/.cpp` | Playlist page | Layheang | "Coming soon" |
| `src/routes/WebUtils.h/.cpp` | Shared web helpers | Layheang | ✅ |
| `src/routes/BookView.h/.cpp` | Turns a `Book` into page data | Layheang | ✅ |
| `src/routes/TeamApi.h` | List of functions the routes need | Layheang | ✅ |
| `src/routes/TeamApiPreview.cpp` | **Temporary** books, accounts, sessions | Layheang | ✅ temporary |
| `src/models/Book.h/.cpp` | One book | Liem | ✅ |
| `src/models/User.h/.cpp` | One user | Meas | ✅ used, unfinished |
| `src/models/Admin.h/.cpp` | Admin, a kind of User | Meas | 🔴 `Admin.h`; left out of the build |
| `src/ds/Library.h/.cpp` | Linked list of all books | Liem | 🔴 conflict markers |
| `src/ds/History.h/.cpp` | Linked list of reading history | An | 🟡 |
| `src/ds/Playlist.h/.cpp` | Linked list of saved books | An | ⬜ |
| `src/storage/FileManager.h/.cpp` | Save and load files | Meas | ⬜ |
| `src/utils/Session.h` | Login sessions | Meas | ⬜ |
| `src/utils/StringUtils.h` | Cut and join text lines | Meas | ⬜ |
| `CMakeLists.txt` | List of files to build | Meas | ✅ |
| `data/users.txt`, `data/books.txt` | Saved data | Meas | empty |
| `tests/test_*.cpp` | Console tests | feature owner | `test_book.cpp` uses old names; others have no tests |

Frontend (`jolmerl_frontend/`): `templates/` is the HTML, `templates/partials/` holds shared pieces, `static/` holds CSS, JavaScript and images.

### `.h` and `.cpp`

- `.h` says **what exists**: class and function names.
- `.cpp` says **how it works**: the function bodies.
- `#include "X.h"` lets a file use what `X.h` declares.
- `CMakeLists.txt` tells the build **which `.cpp` files** to put together.

## 3. How files connect

```mermaid
flowchart LR
    main["main.cpp"] --> routes["Book, Auth, Admin, Reader,<br/>History, Playlist routes"]
    routes --> web["WebUtils"]
    routes --> view["BookView<br/>(Book and Admin routes)"]
    web --> api["TeamApi.h"]
    api --> book["Book.h"]
    api --> user["User.h"]
    view --> book
    prev["TeamApiPreview.cpp<br/>does the work of TeamApi.h"] --> api
```

An arrow means "includes and uses". `ds/`, `storage/` and `utils/` are **not connected** yet.

## 4. All routes

**GET** asks for a page. **POST** sends a form. Every POST needs the CSRF token.

| Method and address | Route file | Main functions called | Page or result | Who | State |
|---|---|---|---|---|---|
| GET `/` | Book | `discover` → `getAllBooks`, `bookView` | `home.html` | everyone | ✅ |
| GET `/book/<id>` | Book | `details` → `findBook`, `bookView` | `book.html` or 404 | everyone | ✅ |
| GET `/login` | Auth | `login` → `showForm` | `login.html` | everyone | ✅ |
| POST `/login` | Auth | `validCsrf`, `verifyLogin`, `signIn` | redirect or form with error | everyone | ✅ |
| GET `/register` | Auth | `registration` → `showForm` | `register.html` | everyone | ✅ |
| POST `/register` | Auth | `validCsrf`, `registerUser`, `verifyLogin`, `signIn` | redirect or form with error | everyone | ✅ |
| POST `/logout` | Auth | `logout` → `destroySession` | redirect to `/` | everyone | ✅ |
| GET `/admin` | Admin | `dashboard` → `currentUser`, `getAllBooks` | `admin/dashboard.html` | admin | ✅ |
| GET `/admin/stories` | Admin | `later` | Coming soon | admin | later |
| GET, POST `/admin/books/new` | Admin | `later` | Coming soon | admin | later |
| GET, POST `/admin/books/<id>/edit` | Admin | `later` | Coming soon | admin | later |
| POST `/admin/books/<id>/delete` | Admin | `later` | Coming soon | admin | later |
| GET `/reader/<id>` and `/reader/<id>/pdf` | Reader | `later` | Coming soon | signed in | later |
| GET `/history` | History | `later` | Coming soon | signed in | later |
| POST `/history/remove`, `/history/clear` | History | `later` | Coming soon | signed in | later |
| GET `/playlist` | Playlist | `later` | Coming soon | signed in | later |
| POST `/playlist/add`, `/playlist/remove` | Playlist | `later` | Coming soon | signed in | later |
| GET, POST `/write-book`, `/custom-book` | Book | `notReady` | Coming soon | signed in | later |
| GET any other single path or deeper path | `main.cpp` | `errorPage` | 404 page | everyone | ✅ |
| `/static/...` | Crow | none | CSS, JavaScript, images | everyone | ✅ |

"Coming soon" is status 501. A visitor is sent to `/login` first. A normal user gets 403 on admin pages.

## 5. All functions

### 5.1 `main.cpp`

`main()` sets the template folder, creates the app, registers static files and all routes, adds the not-found route, and runs on `127.0.0.1:8080`.

### 5.2 Routes (Layheang)

| File | Function | Job |
|---|---|---|
| every route file | `registerXRoutes(app)` | Tell Crow which code runs for each address |
| BookRoutes | `lower(text)` | Make text lowercase |
| BookRoutes | `parameter(request, name)` | Read a value from the address, such as `q` |
| BookRoutes | `discover(request)` | Search, filter, show home |
| BookRoutes | `details(request, id)` | Show one book or 404 |
| AuthRoutes | `trim(text)` | Remove spaces at both ends |
| AuthRoutes | `cleanUsername(text)` | Trim and make lowercase |
| AuthRoutes | `validUsername(text)` | 3 to 24 letters, numbers or `_` |
| AuthRoutes | `showForm(...)` | Show login or register again, never with the password |
| AuthRoutes | `badToken(request)` | Show the 400 error |
| AuthRoutes | `login(request)` | Handle `/login` |
| AuthRoutes | `registration(request)` | Handle `/register` |
| AuthRoutes | `signIn(request, user)` | New session, cookie, redirect |
| AuthRoutes | `logout(request)` | End the session |
| AdminRoutes | `dashboard(request)` | Check admin, list books |
| Admin, Reader, History, Playlist | `later(request)` | Check access, say Coming soon |

### 5.3 `WebUtils` (Layheang)

| Function | Input → result |
|---|---|
| `cookie(request, name)` | → cookie value, or `""` |
| `setCookie(response, name, value)` | Ask the browser to keep a cookie |
| `clearCookie(response, name)` | Ask the browser to delete it |
| `currentUser(request)` | → signed-in `User*`, or `nullptr` |
| `formData(request)` | → the POST form (large forms are ignored) |
| `field(form, name)` | → one form value, or `""` |
| `validCsrf(request, form)` | → `true` if form token = cookie token |
| `makePage(request, activeUrl)` | → page data: menu, user, CSRF token |
| `render(template, page, status)` | → HTML response |
| `errorPage(request, status, heading, detail)` | → error response |
| `redirect(location)` | → status 303 |
| `signInFirst(returnPath)` | → go to login, remember where to return |
| `isLocalPath(path)` | → `true` if safe to redirect to |
| `notReady(request, access, ...)` | → login, 403, or Coming soon |

`bookView(book)` in `BookView.cpp` → data named `id`, `title`, `author`, `category`, `year`, `file_type`, `description`, `detail_url`, `read_url`, `cover_url`.

### 5.4 `TeamApi.h` and `TeamApiPreview.cpp` (temporary)

| Function | Job now |
|---|---|
| `getAllBooks()` | Return 14 sample books |
| `findBook(id)` | → `Book*` or `nullptr` |
| `registerUser(username, password, error)` | Add an account; `false` if the name is taken |
| `verifyLogin(username, password)` | → `User*` or `nullptr` |
| `findUserById(id)` | → `User*` or `nullptr` |
| `createSession(userId)` | Make a token and remember token → user ID |
| `findUserId(token)` | → user ID, or `-1` |
| `destroySession(token)` | Forget the token |
| `randomToken()` | Make 32 random characters |

Inside the file: `sampleBooks()`, `accounts()` and `sessions()` hold the data. `storeMutex` stops two requests from changing accounts or sessions at the same time.

### 5.5 `Book` (Liem)

One book. Its data is **private**. Other code reads it through **getters**. This is **encapsulation**.

| Function | Job |
|---|---|
| `Book(id, title, author, category, filePath, fileType, totalPages, postedBy, year, description)` | Constructor: creates a book |
| `getID`, `getTitle`, `getAuthor`, `getCategory` | Read basic data |
| `getFilepath`, `getFiletype`, `getTotalpage`, `getPostedby`, `getYear`, `getDescrip` | Read the rest |
| `updateData(...)` | Change everything except the ID |

### 5.6 `User` and `Admin` (Meas)

| Function | Job |
|---|---|
| `User()` | Empty user |
| `User(id, username, password, role)` | Create a user; throws an error for bad data |
| `id`, `username`, `password`, `role` | Read data |
| `isAdmin()` | `true` if role is `"admin"` |
| `requireText`, `require` | Check data in the constructor |

`class Admin : public User` is **inheritance**: Admin gets what User has. It does not compile now because `Admin::isAdmin()` says `override`, but `User::isAdmin()` is not `virtual`.

Known points: the field is `password_`, but the plan is to store a **hash**. `requireText` does not reject text made only of spaces.

### 5.7 `Library` (Liem) 🔴

| Function | Job |
|---|---|
| `Library()` | Start empty |
| `~Library()` | Destructor: delete all nodes |
| `addBook(book)` | Add at the end; `false` if the ID exists |
| `findBook(id)` | → `const Book*` or `nullptr` |
| `updateBook(id, ...)` | Change a book; `false` if not found |
| `deleteBook(id)` | Remove a book; **has bugs** |
| `getAllBooks()` | ⬜ not written; the website will need it |

### 5.8 `History` (An) 🟡

`Node` holds `bookID` (text), `lastPage`, `prev` and `next`. `getbookid()` returns the ID.

| Function | State |
|---|---|
| `History(value)` | Written: sets `size` to the given value and empties the list. Start with 0 |
| `~History()` and `clearNodes()` | Written: delete all nodes |
| `addOrUpdate(id, page)` | Written, with a bug: it does not check the last node, so it can add a duplicate |
| `removeBook(id)` | Written, with a bug: `size` and `current` are not updated |
| `search(id)` | Empty |
| `updatePage(id, page)` | Declared, no body |

Still planned on the task cards: clear, previous book, next book, and resume the saved page.

### 5.9 `Playlist`, `FileManager`, `Session`, `StringUtils` ⬜

No functions are written. The cards plan:

| Part | Planned jobs |
|---|---|
| `Playlist` | add, remove, next, previous |
| `FileManager` | load and save books, users, history, playlist; copy TXT/PDF files |
| `StringUtils` | cut a line into fields and handle `\|` and new lines |
| `Session` | one token for each signed-in browser; logout |

Function names the routes expect are in section 5.4 and in `TEMPLATE_VARIABLES.md`, plus `loadBooks(path, library)`.

## 6. How a new user is created

### Today ✅

```mermaid
sequenceDiagram
    participant B as Browser
    participant A as AuthRoutes
    participant T as TeamApiPreview
    participant U as User
    B->>A: POST /register (name, username, password, token)
    A->>A: validCsrf, check lengths and characters
    A->>T: registerUser(username, password, error)
    T->>T: is the username taken?
    T->>U: User(newId, username, "preview-only", "user")
    T->>T: put the account in the accounts map
    A->>T: verifyLogin(username, password)
    A->>T: createSession(user id)
    A-->>B: 303 redirect + jm_session cookie
```

1. `register.html` sends the form to `/register`.
2. `registration()` checks the token, then name (1 to 80), username (3 to 24) and password (8 to 128).
3. `registerUser()` looks for the same username. If taken, the form shows an error (409).
4. New ID = biggest ID + 1.
5. It creates a `User` and stores it with the password **in a map in memory**.
6. `verifyLogin()` finds the user, `signIn()` creates a session, and the browser is redirected.

| Data | Where it is now | After the server stops |
|---|---|---|
| Username, ID, role | `User` inside the `accounts()` map | lost |
| Password | plain text next to it, **temporary only** | lost |
| Name from the form | checked, **not saved** (`User` has no name) | - |
| Session | `sessions()` map and the `jm_session` cookie | the server forgets it |

**`data/users.txt` is not changed.** The two demo accounts are made again at the next start.

### Planned ⬜

```text
check input → username free? → HASH the password → create User
→ add to the user list in memory → FileManager saves data/users.txt
At the next start: FileManager reads users.txt → user list
```

A **hash** is a scrambled form made by a one-way password function. Store the hash, never the password. At login, check the typed password against the saved hash with the same hashing library. Use a real password-hashing function, **not** `std::hash`. Meas chooses it.

## 7. Login, session and logout ✅

| Step | What happens | Function |
|---|---|---|
| Open `/login` | Browser gets the form and a CSRF token | `showForm`, `makePage` |
| Send the form | Token is compared | `validCsrf` |
| Check account | Wrong → form with error (400) | `verifyLogin` |
| Remember user | Old session ends; new token | `destroySession`, `createSession` |
| Redirect | Wanted page, else admin → `/admin`, user → `/` | `signIn` |
| Next request | Cookie → user ID → user | `currentUser`, `findUserId`, `findUserById` |
| Logout | Session and cookie removed | `logout`, `destroySession` |

**CSRF token:** stops another website from making your browser send an unwanted form.

## 8. Books

### Today ✅

```text
GET /?q=mara → discover → getAllBooks → compare title and author
            → bookView for each match → home.html → browser
GET /book/1  → details → findBook(1) → bookView → book.html
```

The template uses the same names as the C++ data: `page.context["query"]` appears as `{{query}}`, and `row["title"]` as `{{title}}`.

### Planned admin book flow ⬜

```text
Add:    admin form → AdminRoutes checks admin → FileManager copies the file
        → Library::addBook → FileManager saves books.txt → redirect
Edit:   ... → Library::updateBook → save
Delete: ... → Library::deleteBook → remove from every history and playlist → save
```

### Planned reading flow ⬜

```text
/reader/1 → check user → findBook → read page text → History add or update
          → save history file → reader.html
```

## 9. Files and `FileManager`

⬜ **Nothing is saved to files yet.** `FileManager` has no functions.

| File (planned) | One line holds | Loaded into |
|---|---|---|
| `data/users.txt` | id, username, password hash, role | user list |
| `data/books.txt` | the 10 `Book` values | `Library` |
| `data/history/<userId>.txt` | book ID, last page | `History` |
| `data/playlist/<userId>.txt` | book ID | `Playlist` |
| `data/books/` | the TXT and PDF files | read when needed |

The line format is **not agreed**. The plan is fields separated by `|`.

**The rule:** load at start → work in memory → save after every change.

### Learning example: save and load users

This is an **example, not project code**. It was compiled with `User.cpp` and run: it saved two users and loaded both again.

```cpp
bool saveUsers(const string& path, const vector<User>& users)
{
    ofstream file(path); // ofstream = write to a file (replaces the old text)
    if (!file)
        return false;
    for (const auto& user : users)
        file << user.id() << '|' << user.username() << '|'
             << user.password() << '|' << user.role() << '\n';
    file.flush();
    return static_cast<bool>(file);
}

bool loadUsers(const string& path, vector<User>& users)
{
    ifstream file(path); // ifstream = read from a file
    if (!file)
        return false;
    users.clear();
    string line;
    while (getline(file, line)) {       // read one line
        stringstream parts(line);
        string id, username, hash, role;
        getline(parts, id, '|');        // cut the line at each |
        getline(parts, username, '|');
        getline(parts, hash, '|');
        getline(parts, role);
        // stoi and User() throw an error if the line is bad.
        users.push_back(User(stoi(id), username, hash, role));
    }
    return true;
}
```

It needs `<fstream>`, `<sstream>`, `<string>`, `<vector>` and `models/User.h`. In the example, the "password" value is a made-up hash. The file looks like this:

```text
1|reader|example-hash-1|user
2|dara|example-hash-2|user
```

The real version still needs: error handling for bad lines, no `|` or new line inside a field, and a safe way to replace the file so a crash cannot leave it half written.

## 10. Doubly linked lists

Each **node** holds data and two pointers: `prev` (before) and `next` (after). `head` is the first node and `tail` the last.

```text
nullptr ← [Book 1] ⇄ [Book 2] ⇄ [Book 3] → nullptr
            head                  tail
```

**Pointer words:** `Node*` is the address of a node. `nullptr` means "no node". `a->next` means "the `next` of the node `a` points to". `new` creates a node; `delete` frees it.

### `Library::addBook`

1. Walk from `head` to the end. If the same ID exists, return `false`.
2. `new Node(book, tail, nullptr)`: its `prev` is the old tail.
3. Empty list: `head` and `tail` both become the new node.
4. Otherwise: `tail->next = newNode;` then `tail = newNode;`.

### `findBook` and `updateBook`

Walk with `current = current->next` until the ID matches. `find` returns the book's address. `update` calls `updateData`. If the walk reaches `nullptr`, the book is not there.

### Delete: the correct idea

1. **Search first** until you find the ID. Stop if it is not found.
2. If it has a previous node, set `previous->next` to the following node. Otherwise move `head`.
3. If it has a following node, set `following->prev` to the previous node. Otherwise move `tail`.
4. `delete` the node and lower `size`.

The current `deleteBook` is wrong because it removes a node when the ID does **not** match, and it can follow `nullptr`. Also `addBook` never raises `size`. Liem owns the fix.

### History and Playlist

History keeps the books a user read, with the saved page. Playlist keeps saved books. Two pointers let you move **back and forward**. A destructor deletes every node, so no memory is left over.

## 11. How to create a function and call it from a route

Example: show how many books are in a category at `/count/Travel`. It was compiled and run on a test copy: `Travel` gave 2, `Literary` 3, `Nope` 0. **It is not added to your project.**

**Step 1: decide** the name, input and result: `countBooksInCategory(books, category)` → `int`.

**Step 2: declare it** in a new file `src/routes/BookCount.h`:

```cpp
#pragma once

#include <string>
#include <vector>

#include "models/Book.h"

// How many books are in this category?
int countBooksInCategory(const std::vector<jolmerl::Book>& books, const std::string& category);
```

**Step 3: write it** in `src/routes/BookCount.cpp`:

```cpp
#include "BookCount.h"

using namespace std;

int countBooksInCategory(const vector<jolmerl::Book>& books, const string& category)
{
    int count = 0;
    for (const auto& book : books)
        if (book.getCategory() == category)
            count++;
    return count;
}
```

- `const ... &` means "use the original, do not copy or change it".
- `for (const auto& book : books)` means "for each book".

**Step 4: include it** at the top of `main.cpp`:

```cpp
#include "routes/BookCount.h"
#include "routes/TeamApi.h"
```

**Step 5: call it from a route** in `main.cpp`, above the not-found route:

```cpp
CROW_ROUTE(app, "/count/<string>")([](const std::string& category) {
    const int count = countBooksInCategory(jolmerl::getAllBooks(), category);
    crow::response response(std::to_string(count));
    response.set_header("Content-Type", "text/plain");
    return response;
});
```

`<string>` takes the last part of the address and gives it to `category`.

**Step 6: add the `.cpp`** to `add_executable` in `CMakeLists.txt`: `src/routes/BookCount.cpp`. This is Meas's file, so tell Meas.

**Step 7: build, run, test** (section 12), then open `http://127.0.0.1:8080/count/Travel`. A category name with spaces would need extra work.

In real project code, put a route in its feature's route file, not in `main.cpp`.

## 12. Build, run, test

From the `jolmerl` folder. Stop a running server first with **Ctrl+C**.

```powershell
cmake --build jolmerl_backend/build
```

```powershell
.\jolmerl_backend\build\jolmerl_backend.exe
```

Open `http://127.0.0.1:8080`. If the build fails, read the **first** `error` line: it usually gives the file and line number. HTML and CSS changes only need a browser refresh.

| Test | Expected |
|---|---|
| Search `MARA` | 1 book |
| Search `zzzz` | "No books found" |
| `/book/999` | "Book not found" |
| `/admin` without signing in | login page |
| Register, log out, log in again while the server runs | works |
| Restart the server, log in with that new account | fails: not saved yet |
| Normal user opens `/admin` | "Not allowed" |

Use made-up passwords only.

## 13. Teacher questions

| Question | Short answer |
|---|---|
| What is a route? | The code Crow runs for an address and request type. |
| Frontend and backend? | HTML and CSS are the frontend. The C++ server is the backend. |
| GET and POST? | In our project, GET asks for a page and POST sends a form. |
| How does data reach HTML? | The route puts it in `context`; the template uses the same name in `{{ }}`. |
| What is encapsulation? | Data is private or protected and used through functions, as in `Book`. |
| Where is inheritance? | `class Admin : public User`. It does not compile yet. |
| Why a doubly linked list? | We can move both ways and unlink a node after finding it. |
| Is the website using it? | Not yet. It uses temporary books in a vector. |
| How is a new user saved? | Only in memory now. The plan is a password hash in `users.txt`. |
| Why a session? | So the server knows who sends the next request. |
| Why check admin in C++? | Anyone can type `/admin`; hiding the button is not enough. |
| What is not finished? | Real accounts, file saving, Library connection, reader, history, playlist, admin book changes. |

If asked about AI help, answer honestly and follow your class rules. Explain only what you understand.

## 14. Study order

1. Sections 1 to 3: the picture and files.
2. Sections 4, 6, 7, 8: follow real requests with the code open.
3. Section 11: type the example yourself on a practice branch.
4. Sections 9 and 10: files and linked lists.
5. Section 13: answer without looking.
