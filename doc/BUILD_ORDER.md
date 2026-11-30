# JolMerl C++ build order and workflow

Status on 26 November: the Crow server shows Discover and book details using three hard-coded books. Book, User and Admin only have starter headers. Library, History, Playlist, FileManager, sessions, string helpers and the other routes are not implemented.

Function names marked `*` are suggestions. The others come from the proposal or the task assignments. Agree on all signatures before coding.

## 1. Which to build first

```mermaid
flowchart TD
    S0["0. Agree function signatures and file formats (everyone)"]
    S1["1. Book (Liem)"]
    S2["2. Library DLL: add, find (Liem)"]
    S3["3. StringUtils + FileManager books (Meas)"]
    S4["4. Connect Library to Crow pages (Layheang)"]
    S5["5. User, Admin, FileManager users (Meas)"]
    S6["6. Login, register, session (Meas + Layheang)"]
    S7["7. Admin add, edit, delete, upload (Liem + Meas + Layheang)"]
    S8["8. TXT / PDF reader (Layheang + Liem + Meas)"]
    S9["9. History: save page, resume, delete, clear (An)"]
    S10["10. History back/forward + Playlist (An)"]
    S11["11. Extras: custom book, write book, stories (everyone)"]

    S0 --> S1 --> S2 --> S3 --> S4
    S0 --> S5 --> S6
    S4 --> S7
    S6 --> S7
    S7 --> S8
    S9 --> S8
    S0 --> S9
    S8 --> S10 --> S11
```

An can build and test the History DLL at the same time as steps 1 to 7, because it needs only book IDs and page numbers.

## 2. Features and functions

| Step | Feature | Functions | Files in `jolmerl_backend/src` | Done when |
|---|---|---|---|---|
| 1 | Book data | constructor*, getters*, setters* | `models/Book` | A Book holds all proposal fields |
| 2 | Library DLL | `addBook`, `findBook`, then `updateBook`, `deleteBook`, destructor | `ds/Library` | `tests/test_library.cpp` passes with 0, 1 and many books |
| 3 | Save books | `split`*, `escape`*, `loadBooks`*, `saveBooks`* | `utils/StringUtils`, `storage/FileManager` | Books are still there after a restart |
| 4 | Real catalog | replace `previewBooks` with Library | `routes/BookRoutes`, `main.cpp` | Pages show books from `data/books.txt` |
| 5 | Accounts | `registerUser`*, `verifyPassword`*, `isAdmin`, `loadUsers`*, `saveUsers`* | `models/User`, `models/Admin`, `storage/FileManager` | Account survives a restart, only a password hash is saved |
| 6 | Login | `createSession`*, `findUser`*, `destroySession`* | `utils/Session`, `routes/AuthRoutes` | User and admin can log in and out |
| 7 | Admin books | `uploadBook`, `editBook`, `deleteBook`, `copyBookFile`* | `models/Admin`, `storage/FileManager`, `routes/AdminRoutes` | Admin adds a TXT book, and a normal user gets 403 |
| 8 | Reader | `pageCount`*, `getPage`*, `readContent`* | `models/Book`, `storage/FileManager`, `routes/ReaderRoutes` | User reads page by page |
| 9 | History | `addOrUpdate`, `updatePage`, resume lookup, `remove`, `clear`, `loadHistory`*, `saveHistory`* | `ds/History`, `routes/HistoryRoutes` | Book reopens on the saved page |
| 10 | Navigation and playlist | `previousBook`, `nextBook`, `addBook`, `removeBook`, `next`, `previous`, `loadPlaylist`*, `savePlaylist`* | `ds/History`, `ds/Playlist`, their routes | Back/forward and playlist work after a restart |
| 11 | Extras | `createStory`, custom book, write and post | `models/Admin`, routes | Only after steps 1 to 10 work |

Rules: write our own doubly linked lists (no `std::list`). Library, History and Playlist must not include Crow. Test each list in the console before connecting it to a page.

## 3. Program workflow

```mermaid
flowchart TD
    A([Start server]) --> B["FileManager loads users and books"]
    B --> C["Fill Library DLL"]
    C --> D{Logged in?}
    D -- No --> E["Register or log in"]
    E --> F["Create session, load that user's History and Playlist"]
    F --> D
    D -- Yes --> G{Role}
    G -- User or Admin --> H["Browse and search"]
    H --> I["Open book at saved page"]
    I --> J["Next / previous page"]
    J --> K["History.addOrUpdate, then save file"]
    H --> L["Playlist add or remove, then save file"]
    G -- Admin only --> M["Upload, edit or delete book"]
    M --> N["Update Library, then save file"]
    D -- Log out --> O["Destroy session"]
```

## 4. How one request moves through the code

```mermaid
sequenceDiagram
    participant B as Browser
    participant R as Route (Crow)
    participant C as Core (Library / History)
    participant F as FileManager
    B->>R: Request
    R->>R: Check session and role
    R->>C: Call function
    C-->>R: Result
    R->>F: Save, only if data changed
    F-->>R: Success or error
    R-->>B: HTML page or redirect
```
