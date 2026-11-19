# JolMerl backend

C++ team workspace. Crow renders the shared frontend templates and serves public assets at `/static/`. CMake resolves both paths from the source tree so the executable can start from another working directory.

## Build and run the Crow preview

```sh
cmake -S . -B build
cmake --build build
```

Use CMake 3.18 or newer and a C++17 compiler. Run `build/jolmerl_backend.exe` for MinGW, `build/Debug/jolmerl_backend.exe` for Visual Studio, or `build/jolmerl_backend` on Linux/macOS. Open [Discover on Crow](http://127.0.0.1:8080/).

The Crow preview implements `GET /`, title/author search via `q`, category filtering via `category`, and `GET /book/:id`. Discover and book details use three shared catalog fixtures. Unknown book IDs return a styled HTTP 404. Login, reader, history, playlist, and admin routes still require integration. The Python preview remains available for testing those flows on port 8765.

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
