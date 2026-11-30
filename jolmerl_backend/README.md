# JolMerl backend

C++ team workspace. Crow renders the shared frontend templates and serves public assets at `/static/`. CMake resolves both paths from the source tree so the executable can start from another working directory.

## Build and run the Crow preview

```sh
cmake -S . -B build
cmake --build build
```

Use CMake 3.18 or newer and a C++17 compiler. Run `build/jolmerl_backend.exe` for MinGW, `build/Debug/jolmerl_backend.exe` for Visual Studio, or `build/jolmerl_backend` on Linux/macOS. Open [Discover on Crow](http://127.0.0.1:8080/).

The Crow preview implements the Check 1 pages: `GET /` (search via `q`, filter via `category`), `GET /book/:id`, `/register`, `/login`, `POST /logout` and `GET /admin`; and the Check 2 pages: `/reader/:id` (TXT and PDF) and admin add, edit and delete. History, playlist, writing and stories require sign-in and show "Coming soon". The Python preview remains available for those flows on port 8765.

**Connected to the team's code:** books are held in the `Library` linked list and saved to `data/books.txt`; book files are in `data/books/`; accounts are saved as password hashes in `data/users.txt`; each user's reading position uses the `History` linked list and is saved in `data/history/`. Only sign-in sessions are lost when the server stops. `src/routes/TeamApi.cpp` makes these connections.

On the first start the server adds the 14 sample books, and the demo accounts `reader` and `admin` (the same sign-in as the Python demo, saved as hashes). That password is public: change it before using real data. There is no HTTPS, so the server listens on this computer only.

**Do not commit `data/users.txt` or `data/books.txt` after running the server.** They are your local data.

The first CMake configure downloads pinned Crow and Asio source archives. See [dependency setup](external/README.md) for local source overrides.

## Responsibilities

- routes: request parsing, access checks, core calls, Mustache rendering.
- models: Book, User, Admin with private fields and inheritance.
- ds: custom doubly linked Library, History and Playlist; define ownership/copy behavior.
- storage: pipe-delimited TXT persistence and book file handling.
- utils: parsing and per-browser sessions.
- tests: console DLL checks independent of Crow.

Use the [frontend route and data contract](../jolmerl_frontend/TEMPLATE_VARIABLES.md) when implementing the remaining handlers.

## Console test

Build, then run (from this folder):

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

There are four programs: storage (users, text fields, hashing, accounts, sessions, files), library, history and history operations. None needs Crow, and none uses `data/`.

If the link step says `cannot open output file ... Permission denied`, the server is still running. Stop it with Ctrl+C and build again.

## Text file formats

One record per line. Fields are separated by `|`. Inside a field, `\` means a backslash, `\p` means `|`, `\n` a new line and `\r` a return. Empty fields are allowed. Files are UTF-8.

| File | Fields |
| --- | --- |
| `data/users.txt` | `id\|username\|passwordHash\|role` (`user` or `admin`) |
| `data/books.txt` | `id\|title\|author\|category\|filePath\|fileType\|totalPages\|postedBy\|year\|description` |
| `data/history/<userId>.txt` | `bookId\|lastPage` |
| `data/playlist/<userId>.txt` | `bookId` |

The line order is the list order. A missing file means nothing is saved yet. A damaged line stops the load and leaves the file unchanged. Saving writes a `.tmp` copy first; the old file is moved to `.bak` during the swap. If the program stops exactly then, rename the `.bak` file back.

Password hash: `pbkdf2-sha256$600000$<salt>$<hash>`, made with the Windows cryptography library (`bcrypt`). The core code therefore builds on **Windows only**.

## Not connected yet

- Playlist: `Playlist` is not written yet (Check 3). Its file functions are tested.
- History and playlist pages show "Coming soon" (Check 3).
- Writing, importing and admin stories are extras.
