# JolMerl backend

C++ team workspace. Routes render sibling `../jolmerl_frontend/templates` and serve its `static/` directory at `/static/`. Run from a configured project root; resolve paths explicitly rather than depending on the shell working directory.

## Build the current console scaffold

```sh
cmake -S . -B build
cmake --build build
```

Run `build/jolmerl_backend.exe` for MinGW, `build/Debug/jolmerl_backend.exe` for Visual Studio, or `build/jolmerl_backend` on Linux/macOS.

Only the console entry point and initial model skeletons are compiled. Crow/Asio are not installed; `external/crow_all.h` deliberately errors if used until replaced. Route, DLL, storage, utility, and test files are clearly labeled placeholders. There is no working web server or implemented DLL test suite yet.

Known environment blocker: the installed g++ cannot launch its required `as.exe` assembler. Build verification remains pending toolchain repair.

## Responsibilities

- routes: request parsing, access checks, core calls, Mustache rendering.
- models: Book, User, Admin with private fields and inheritance.
- ds: custom doubly linked Library, History and Playlist; define ownership/copy behavior.
- storage: pipe-delimited TXT persistence and book file handling.
- utils: parsing and per-browser sessions.
- tests: console DLL checks independent of Crow.

`data/users.txt` and `data/books.txt` start empty; choose and document their record format before implementation. They are not a conversion of the earlier CSV design. The earlier scaffold and CSV headers are preserved in `../docs/legacy-scaffold/`.
