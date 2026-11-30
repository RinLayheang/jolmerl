# JolMerl backend

C++ team workspace. Crow renders the shared frontend templates and serves public assets at `/static/`. CMake resolves both paths from the source tree so the executable can start from another working directory.

## Build and run the Crow preview

```sh
cmake -S . -B build
cmake --build build
```

Use CMake 3.18 or newer and a C++17 compiler. Run `build/jolmerl_backend.exe` for MinGW, `build/Debug/jolmerl_backend.exe` for Visual Studio, or `build/jolmerl_backend` on Linux/macOS. Open [Discover on Crow](http://127.0.0.1:8080/).

The Crow preview implements the Check 1 pages: `GET /` (search via `q`, filter via `category`), `GET /book/:id`, `/register`, `/login`, `POST /logout` and `GET /admin`. Reader, history, playlist, writing and admin book routes require sign-in and show "Coming soon". The Python preview remains available for those flows on port 8765.

**Temporary data:** `src/routes/TeamApiPreview.cpp` supplies 14 sample books and the same demo accounts as the Python demo (`reader` and `admin`, shown on the login page). It is **not real security**: passwords are plain text in memory, and new accounts disappear when the server stops. Never type a real password. See "Team function names" in the frontend contract.

`Admin.cpp` is left out of the build until `Admin.h` compiles.

The first CMake configure downloads pinned Crow and Asio source archives. See [dependency setup](external/README.md) for local source overrides.

## Responsibilities

- routes: request parsing, access checks, core calls, Mustache rendering.
- models: Book, User, Admin with private fields and inheritance.
- ds: custom doubly linked Library, History and Playlist; define ownership/copy behavior.
- storage: pipe-delimited TXT persistence and book file handling.
- utils: parsing and per-browser sessions.
- tests: console DLL checks independent of Crow.

Use the [frontend route and data contract](../jolmerl_frontend/TEMPLATE_VARIABLES.md) when implementing the remaining handlers.

`data/users.txt` and `data/books.txt` start empty; choose and document their record format before implementation. They are not a conversion of the earlier CSV design. The earlier scaffold and CSV headers are preserved in `../docs/legacy-scaffold/`.
