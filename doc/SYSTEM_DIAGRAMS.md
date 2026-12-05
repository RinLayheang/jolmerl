# JolMerl system diagrams

Made 30 November 2026 from the code on local `main` (commit `651f58f`) and the "jolmerl c++" Notion board (48 current tasks). Task links between cards are **worked out from the card notes and file lists**. The board does not store them.

## 1. Database diagram

JolMerl saves data in text files, not in a database. This is the target design from the proposal.

```mermaid
erDiagram
    USER ||--o{ HISTORY_ENTRY : has
    USER ||--o{ PLAYLIST_ENTRY : saves
    BOOK ||--o{ HISTORY_ENTRY : "appears in"
    BOOK ||--o{ PLAYLIST_ENTRY : "appears in"
    USER |o--o{ BOOK : posts

    USER {
        int id PK
        string username UK
        string passwordHash
        string role "user or admin"
    }
    BOOK {
        int id PK
        string title
        string author
        string category
        string filePath
        string fileType "txt or pdf"
        int totalPages
        int postedBy FK "user id, 0 = built-in"
        int year "0 = unknown"
        string description
    }
    HISTORY_ENTRY {
        int userId PK "from the file name"
        int bookId PK "links to BOOK"
        int lastPage "1 or more"
    }
    PLAYLIST_ENTRY {
        int userId PK "from the file name"
        int bookId PK "links to BOOK"
    }
```

| Table | File | In memory |
|---|---|---|
| USER | `data/users.txt` | `User`, `Admin` |
| BOOK | `data/books.txt` | `Library` (doubly linked list) |
| HISTORY_ENTRY | `data/history/<userId>.txt` | `History` (doubly linked list) |
| PLAYLIST_ENTRY | `data/playlist/<userId>.txt` | `Playlist` (doubly linked list) |
| Book content | `data/books/` (`.txt`, `.pdf`) | read when needed |

Where the code differs from this design:

| Design | Code now |
|---|---|
| `passwordHash` | `User` has a `password_` field |
| `bookId` is `int` | `History` stores `bookID` as `string` |
| `PLAYLIST_ENTRY` | `Playlist` is not written yet |
| Files hold records | `users.txt` and `books.txt` are empty; the line format is not decided |

## 2. System backend diagram

![JolMerl backend diagram, coloured by owner](assets/jolmerl-backend-diagram.svg)

### Where your routes connect

| Your route (🟦 Rin) | Connects to | Owner | What it needs |
|---|---|---|---|
| `AuthRoutes` | `User`, `Session` | 🟪 Meas | register, check login, create and end a session |
| `AdminRoutes` | `User` and `Admin` | 🟪 Meas | check the admin role |
| `AdminRoutes` | `Library` | 🟩 Liem | `addBook`, `updateBook`, `deleteBook`, upload check |
| `BookRoutes` | `Library`, `Book` | 🟩 Liem | `findBook`, book list, getters |
| `ReaderRoutes` | `Session` | 🟪 Meas | who is signed in |
| `ReaderRoutes` | `Library` | 🟩 Liem | `findBook`, TXT pages |
| `ReaderRoutes` | `History`, `Playlist` | 🟧 An | saved page, previous and next book |
| `HistoryRoutes` | `History` | 🟧 An | list, `remove`, `clear` |
| `PlaylistRoutes` | `Playlist` | 🟧 An | `addBook`, `removeBook`, list |
| All routes that read or save | `FileManager` | 🟪 Meas | load, save, safe book-file reads |

Function names come from the task cards. Some are not in the code yet.

In the planned design, a route calls a core class, then `FileManager` saves the change. At start, `FileManager` fills the lists from the files. The core classes do not include Crow.

### One request, planned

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
    R->>F: read the page text
    F-->>R: text
    R->>H: addOrUpdate(5, 2)
    R->>F: save history file
    R->>T: render reader.html
    T-->>U: HTML page
```

## 3. Code problems found

The first three are compiler errors from a `g++ -fsyntax-only` check. The rest come from reading the code and were not run.

| # | Problem | File | Owner |
|---|---|---|---|
| 1 | Git conflict markers (`<<<<<<<`, `>>>>>>>`) are committed | `ds/Library.h`, `ds/Library.cpp` | Liem |
| 2 | `BookRoutes` calls `id()`, `title()`; `Book` now has `getID()`, `getTitle()` | `routes/BookRoutes.cpp`, `models/Book.h` | Rin and Liem |
| 3 | `Admin::isAdmin()` says `override`, but `User::isAdmin()` is not `virtual` | `models/Admin.h`, `models/User.h` | Meas |
| 4 | `deleteBook` follows an empty pointer when the book is not first; `size` never goes up | `ds/Library.cpp` | Liem |
| 5 | `addOrUpdate` skips the last node, so it can add a duplicate; `remove` does not lower `size`, so adding after removing all can crash; `search` is empty | `ds/History.cpp` | An |
| 6 | `User` keeps a password field, not a password hash | `models/User.h` | Meas |

Problems 2 and 3 stop the server build: both files are part of it. An old `jolmerl_backend.exe` in `build/` does not prove the current code builds. `tests/test_book.cpp` also uses the old getter names.

## 4. Task workflow

`A --> B` means B needs A.

**Box colour = owner:** 🟦 Rin · 🟩 Liem · 🟧 An · 🟪 Meas · ⬜ Everyone

**🔴 Red thick arrow = handoff:** the work passes to another owner, so those two people need to connect. A black arrow stays with the same owner. A thicker box border marks a card that is In progress.

### 4.1 Big picture

Each step here has more than one card and some have more than one owner, so it has no owner colour.

```mermaid
flowchart LR
    F["Foundation<br/>build and contract"] --> C["Catalog"]
    F --> L["Login"]
    C --> AD["Admin"]
    L --> AD
    C --> RD["Reader"]
    L --> RD
    H["History DLL"] --> RD
    RD --> HP["History and playlist pages"]
    P["Playlist DLL"] --> HP
    AD --> T["End-to-end test"]
    HP --> T
    T --> X["Extras"]
    T --> FIN["Final code and report"]
    FIN --> PR["Presentation"]
```

### 4.2 Foundation, catalog and admin

```mermaid
flowchart LR
    R2["R2 Review flows<br/>IN PROGRESS"]:::rin --> R3["R3 Route contract"]:::rin
    R3 --> R4["R4 Connect Crow"]:::rin
    M1["M1 Repair clean build"]:::meas --> R4
    L1["L1 Book class"]:::liem --> L2["L2 addBook"]:::liem
    L2 --> L3["L3 findBook"]:::liem
    L2 --> L4["L4 updateBook"]:::liem
    L2 --> L5["L5 deleteBook"]:::liem
    M2["M2 TXT parsing"]:::meas --> M9["M9 Save and load catalog"]:::meas
    L2 --> M9
    R4 --> R6["R6 Home and book pages"]:::rin
    L3 --> R6
    M9 --> R6
    R4 --> R5["R5 Shared layout and dashboard"]:::rin
    M3["M3 User and Admin"]:::meas --> M8["M8 Admin permission"]:::meas
    M8 --> R5
    M9 --> L7["L7 TXT/PDF upload"]:::liem
    M9 --> L8["L8 Admin CRUD with files"]:::liem
    L4 & L5 --> L8
    M8 --> L8
    R5 & L7 & L8 --> R8["R8 Admin book form"]:::rin

    style R2 stroke-width:4px
    classDef rin fill:#dbeafe,stroke:#2563eb,stroke-width:2.5px,color:#111
    classDef liem fill:#dcfce7,stroke:#16a34a,stroke-width:2.5px,color:#111
    classDef meas fill:#f3e8ff,stroke:#9333ea,stroke-width:2.5px,color:#111
    linkStyle 2,8,10,11,14,15,16,19,21,22 stroke:#dc2626,stroke-width:3px
```

Also: L6 (Library cleanup and tests, 🟩 Liem) needs L3, L4 and L5. It is left out of the picture to keep the lines clear.

### 4.3 Login

```mermaid
flowchart LR
    M3["M3 User and Admin"]:::meas --> M4["M4 Save and load users"]:::meas
    M2["M2 TXT parsing"]:::meas --> M4
    M4 --> M5["M5 Registration"]:::meas
    M5 --> M6["M6 Login check"]:::meas
    M6 --> M7["M7 Sessions and logout"]:::meas
    R4["R4 Connect Crow"]:::rin --> R7["R7 Login and register pages"]:::rin
    M7 --> R7

    classDef rin fill:#dbeafe,stroke:#2563eb,stroke-width:2.5px,color:#111
    classDef meas fill:#f3e8ff,stroke:#9333ea,stroke-width:2.5px,color:#111
    linkStyle 6 stroke:#dc2626,stroke-width:3px
```

### 4.4 Reader, history and playlist

```mermaid
flowchart LR
    A1["A1 History nodes"]:::an --> A2["A2 History tests"]:::an
    A1 --> A3["A3 addOrUpdate, updatePage"]:::an
    A1 --> A4["A4 remove"]:::an
    A1 --> A5["A5 clear"]:::an
    A1 --> A7["A7 previousBook"]:::an
    A1 --> A8["A8 nextBook"]:::an
    A3 --> A6["A6 Resume page"]:::an
    A9["A9 Playlist add"]:::an --> A10["A10 Playlist remove"]:::an
    A9 --> A11["A11 Playlist next, previous"]:::an
    M2["M2 TXT parsing"]:::meas --> M10["M10 Save and load history, playlist"]:::meas
    A3 --> M10
    A9 --> M10
    A10 & A11 & M10 --> A12["A12 Playlist cleanup, reload test"]:::an
    M7["M7 Sessions"]:::meas --> R9["R9 TXT/PDF reader"]:::rin
    L3["L3 findBook"]:::liem --> R9
    A6 --> R9
    R9 --> R10["R10 History and playlist pages"]:::rin
    A4 & A5 & A7 & A8 --> R10
    A10 & A11 & M10 --> R10

    classDef rin fill:#dbeafe,stroke:#2563eb,stroke-width:2.5px,color:#111
    classDef liem fill:#dcfce7,stroke:#16a34a,stroke-width:2.5px,color:#111
    classDef an fill:#ffedd5,stroke:#ea580c,stroke-width:2.5px,color:#111
    classDef meas fill:#f3e8ff,stroke:#9333ea,stroke-width:2.5px,color:#111
    linkStyle 10,11,14,15,16,17,19,20,21,22,23,24,25 stroke:#dc2626,stroke-width:3px
```

### 4.5 Finish

```mermaid
flowchart LR
    R8["R8 Admin form"]:::rin --> E3["E3 End-to-end test"]:::all
    R10["R10 History, playlist pages"]:::rin --> E3
    A12["A12 Playlist test"]:::an --> E3
    E3 --> E4["E4 Custom book"]:::all
    E3 --> E5["E5 Write a book"]:::all
    E3 --> E6["E6 Admin stories"]:::all
    E3 --> E7["E7 Final code and report"]:::all
    E7 --> E8["E8 Presentation"]:::all

    classDef rin fill:#dbeafe,stroke:#2563eb,stroke-width:2.5px,color:#111
    classDef an fill:#ffedd5,stroke:#ea580c,stroke-width:2.5px,color:#111
    classDef all fill:#e5e7eb,stroke:#4b5563,stroke-width:2.5px,color:#111
    linkStyle 0,1,2 stroke:#dc2626,stroke-width:3px
```

R1 (Apply Poppins) and E2 (project skeleton) are Completed. E1 (topic-talk slides) is To do and no later card needs it.

## 5. All 48 tasks

Board count: 2 Completed, 1 In progress, 45 To do. A card's status can be behind the code.

| ID | Task | Due | Status | Needs |
|---|---|---|---|---|
| **Rin** | | | | |
| R1 | Apply Poppins to mockups | 13 Nov | Completed | - |
| R2 | Review user/admin flows | 13 Nov | In progress | - |
| R3 | Template variables and route contract | 20 Nov | To do | R2 |
| R4 | Connect frontend with Crow | 20 Nov | To do | R3, M1 |
| R5 | Shared layout and admin dashboard | 20 Nov | To do | R4, M8 |
| R6 | Home/catalog and book pages | 20 Nov | To do | R4, L3, M9 |
| R7 | Login and registration pages | 20 Nov | To do | R4, M7 |
| R8 | Admin book form | 27 Nov | To do | R5, L7, L8 |
| R9 | TXT/PDF reader | 27 Nov | To do | M7, L3, A6 |
| R10 | History and playlist pages | 4 Dec | To do | R9, A4, A5, A7, A8, A10, A11, M10 |
| **Liem** | | | | |
| L1 | Book constructors and accessors | 20 Nov | To do | - |
| L2 | `Library::addBook()` | 20 Nov | To do | L1 |
| L3 | `Library::findBook()` | 20 Nov | To do | L2 |
| L4 | `Library::updateBook()` | 20 Nov | To do | L2 |
| L5 | `Library::deleteBook()` | 20 Nov | To do | L2 |
| L6 | Library cleanup and tests | 20 Nov | To do | L3, L4, L5 |
| L7 | Validated TXT/PDF upload | 27 Nov | To do | M9 |
| L8 | Admin book CRUD with files | 27 Nov | To do | L4, L5, M8, M9 |
| **Meas** | | | | |
| M1 | Repair assembler, clean build | 20 Nov | To do | - |
| M2 | TXT parsing and escaping | 20 Nov | To do | - |
| M3 | User and Admin inheritance | 20 Nov | To do | - |
| M4 | Save and load users | 20 Nov | To do | M2, M3 |
| M5 | Account registration | 20 Nov | To do | M4 |
| M6 | Login check | 20 Nov | To do | M5 |
| M7 | Sessions and logout | 20 Nov | To do | M6 |
| M8 | Admin permission checks | 20 Nov | To do | M3 |
| M9 | Save and load catalog | 20 Nov | To do | M2, L2 |
| M10 | Save and load history and playlist | 20 Nov | To do | M2, A3, A9 |
| **An** | | | | |
| A1 | History nodes and insertion | 20 Nov | To do | - |
| A2 | History console tests | 20 Nov | To do | A1 |
| A3 | `addOrUpdate()`, `updatePage()` | 27 Nov | To do | A1 |
| A4 | `History::remove()` | 27 Nov | To do | A1 |
| A5 | `History::clear()` | 27 Nov | To do | A1 |
| A6 | Saved-page resume | 4 Dec | To do | A3 |
| A7 | `History::previousBook()` | 4 Dec | To do | A1 |
| A8 | `History::nextBook()` | 4 Dec | To do | A1 |
| A9 | `Playlist::addBook()` | 4 Dec | To do | - |
| A10 | `Playlist::removeBook()` | 4 Dec | To do | A9 |
| A11 | `Playlist::next()`, `previous()` | 4 Dec | To do | A9 |
| A12 | Playlist cleanup and reload test | 4 Dec | To do | A10, A11, M10 |
| **Everyone** | | | | |
| E1 | Topic-talk slides and mockups | 13 Nov | To do | - |
| E2 | Project structure and skeletons | 20 Nov | Completed | - |
| E3 | End-to-end check | 4 Dec | To do | R8, R10, A12 |
| E4 | Custom-book extra | 12 Dec | To do | E3 |
| E5 | Write-and-post extra | 12 Dec | To do | E3 |
| E6 | Admin stories extra | 12 Dec | To do | E3 |
| E7 | Final code, report, sample library | 12 Dec | To do | E3 |
| E8 | Presentation | TBD | To do | E7 |
