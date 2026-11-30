# JolMerl setup and run guide

JolMerl is a term-project e-library. Both local previews use the same Mustache templates and frontend assets.

| If you want to… | Start | Open |
| --- | --- | --- |
| Demo the reader and admin workflows | Python mock server | [localhost:8765](http://127.0.0.1:8765/) |
| Work on C++ integration | Crow server | [localhost:8080](http://127.0.0.1:8080/) |

Run the commands below from the **`jolmerl` repository root**, the folder containing `jolmerl_frontend` and `jolmerl_backend`. In the current Windows workspace, open PowerShell and run `Set-Location C:\Project\c++term1\jolmerl`.

## Requirements

| Component | What you need |
| --- | --- |
| Both previews | A modern browser with built-in PDF support for the PDF demo |
| Python demo | Python 3.10 or newer with pip. The requirements file pins Flask, pystache, and pypdf. |
| Crow preview | CMake 3.18 or newer, Ninja for the commands below, and a working C++17 compiler and linker. The verified Windows toolchain used MinGW-w64. |
| First setup | Internet access for pip and for the CMake download of Crow 1.2.1 and Asio 1.30.2. |

## Quick setup for teammates (Windows)

Open PowerShell inside the `jolmerl` folder, run `git pull`, then paste each line one at a time.

1. Install the programs (skip any you already have), then **close and reopen PowerShell** inside the `jolmerl` folder.

   ```powershell
   winget install Python.Python.3.12
   winget install Kitware.CMake
   winget install Ninja-build.Ninja
   winget install BrechtSanders.WinLibs.POSIX.UCRT
   ```

2. Install the Python packages.

   ```powershell
   python -m venv .venv
   .\.venv\Scripts\python.exe -m pip install -r requirements.txt
   ```

3. Build the C++ part. The first command is one line. The `-DCMAKE_TLS_CAINFO` flag fixes the SSL certificate error on the first download and assumes Git for Windows is installed in its default folder.

   ```powershell
   cmake -S jolmerl_backend -B jolmerl_backend/build -G Ninja "-DCMAKE_TLS_CAINFO=C:/Program Files/Git/usr/ssl/certs/ca-bundle.crt"
   cmake --build jolmerl_backend/build
   ```

Setup is done when you see `Linking CXX executable jolmerl_backend.exe`. If a command is "not recognized", close and reopen PowerShell. Then see the sections below to run each server.

## Run the Python frontend demo

From PowerShell, create a local virtual environment and install the dependencies once.

```powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
```

Start the demo each time you want to use it.

```powershell
.\.venv\Scripts\python.exe jolmerl_frontend/mockups/demo_server.py
```

On Linux or macOS, use `python3 -m venv .venv` and `.venv/bin/python` for the install and start commands. Keep the server terminal open and visit [localhost:8765](http://127.0.0.1:8765/). Press **Ctrl+C** in that terminal to stop it.

| Role | Username | Password |
| --- | --- | --- |
| Reader | `reader` | `jolmerl-demo` |
| Admin | `admin` | `jolmerl-demo` |

The demo starts with 14 sample books. To verify the reader flow, sign in as `reader` and open **The Last Lighthouse** from **Reading History**. It should resume at page 2. Open **A Map of Small Things** from **Playlist** to try the PDF controls. Sign in as `admin` to try uploading a UTF-8 TXT file, editing its metadata, and deleting the test book.

Demo accounts you create, uploads, profile changes, view counts, catalog edits, and progress reset when the Python process restarts. Drafts of the `reader` and `admin` accounts are kept in `jolmerl_frontend/mockups/.demo_drafts.json` (not committed).

## Build and run the C++ Crow preview

```powershell
cmake -S jolmerl_backend -B jolmerl_backend/build -G Ninja
cmake --build jolmerl_backend/build
.\jolmerl_backend\build\jolmerl_backend.exe
```

On Linux or macOS, run `./jolmerl_backend/build/jolmerl_backend` to start the executable. The [backend guide](jolmerl_backend/README.md) also covers Visual Studio builds. Open [localhost:8080](http://127.0.0.1:8080/). Rebuild after changing C++ files. Templates and static files are read from the source tree, so refresh the page after editing them.

To verify the server, check that Discover shows three covers. Search for **Mara Reyes**, then open **The Last Lighthouse** to see its details. Open [a missing book](http://127.0.0.1:8080/book/missing) to see the styled 404. Use the Python preview for sign-in, readers, playlists, history, writing, and admin workflows.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| Python package import fails | Install requirements with the same virtual-environment Python used to launch the mock server. |
| CMake reports missing Ninja, a compiler, or an assembler | Open a shell configured for your C++ toolchain. Check `cmake --version`, `ninja --version`, and the compiler command such as `g++ --version`. |
| First CMake configure fails with a TLS certificate error | Configure with `-DCMAKE_TLS_CAINFO=<trusted-pem-path>`, using forward slashes on Windows, or follow the [local dependency instructions](jolmerl_backend/external/README.md). |
| A port is already in use | Reuse the JolMerl server already running or stop it with **Ctrl+C** in its terminal. The Python demo also accepts `--port 8766`. |
| Sign-in, the reader, or playlist tools are unavailable on port 8080 | Open the Python demo on port 8765 for those flows. Their C++ routes are pending. |

## Project Structure

```text
jolmerl/
├── jolmerl_frontend/              ← you (HTML/CSS)
│   ├── templates/                 ← pages C++ fills with {{placeholders}}
│   │   ├── partials/
│   │   │   ├── header.html        ← nav bar, used on every page {{>header}}
│   │   │   └── footer.html
│   │   ├── login.html
│   │   ├── register.html
│   │   ├── home.html              ← book list + search
│   │   ├── book.html              ← book details, add to playlist
│   │   ├── reader.html            ← .txt reader, page by page, prev/next
│   │   ├── reader_pdf.html        ← PDF in <iframe src="...#page=N">
│   │   ├── history.html           ← delete one / clear all
│   │   ├── playlist.html
│   │   ├── custom_book.html
│   │   ├── write_book.html
│   │   └── admin/
│   │       ├── dashboard.html
│   │       ├── book_form.html     ← upload / edit book
│   │       └── stories.html
│   ├── static/                    ← served as-is at /static/...
│   │   ├── css/
│   │   │   ├── base.css           ← colors, fonts, reset
│   │   │   ├── components.css     ← buttons, cards, forms, nav
│   │   │   └── pages.css          ← page-specific styles
│   │   ├── img/                   ← logo, icons, default cover
│   │   └── js/pdf-progress.js     ← optional: save PDF page
│   ├── mockups/                   ← same pages with fake data, open directly in browser
│   └── TEMPLATE_VARIABLES.md      ← list of {{names}} each page uses (contract with backend)
│
├── jolmerl_backend/               ← C++ team
│   ├── CMakeLists.txt
│   ├── external/
│   │   ├── crow_all.h
│   │   └── asio/
│   ├── src/
│   │   ├── main.cpp               ← start server, load data, register routes
│   │   ├── routes/                ← Crow only: read request → call core → render page
│   │   │   ├── AuthRoutes.cpp/.h       (login, register, logout)
│   │   │   ├── BookRoutes.cpp/.h       (home, search, book details)
│   │   │   ├── ReaderRoutes.cpp/.h     (read page, prev/next book)
│   │   │   ├── HistoryRoutes.cpp/.h
│   │   │   ├── PlaylistRoutes.cpp/.h
│   │   │   └── AdminRoutes.cpp/.h      (upload, edit, delete, stories)
│   │   ├── models/                ← OOP
│   │   │   ├── Book.cpp/.h
│   │   │   ├── User.cpp/.h
│   │   └── Admin.cpp/.h       (class Admin : public User)
│   │   ├── ds/                    ← your own doubly linked lists
│   │   │   ├── Library.cpp/.h     (DLL of Book)
│   │   │   ├── History.cpp/.h     (DLL: back/forward, resume page)
│   │   │   └── Playlist.cpp/.h    (DLL: next/previous)
│   │   ├── storage/
│   │   │   └── FileManager.cpp/.h (load/save all .txt files, copy PDFs)
│   │   └── utils/
│   │       ├── StringUtils.h      (split by '|')
│   │       └── Session.h          (logged-in user per browser)
│   ├── data/                      ← local disk storage
│   │   ├── users.txt
│   │   ├── books.txt
│   │   ├── history/               (one file per user)
│   │   ├── playlist/
│   │   └── books/                 (1001.txt, 1002.pdf ...)
│   ├── tests/                     ← console tests for each DLL, no server needed
│   │   ├── test_library.cpp
│   │   ├── test_history.cpp
│   │   └── test_playlist.cpp
│   ├── .gitignore                 (build/, data/history/, data/playlist/)
│   └── README.md                  (how to build and run)
│
└── doc/                           ← project proposal and documentation


Start with `jolmerl_frontend/TEMPLATE_VARIABLES.md` and `jolmerl_backend/README.md`. Poppins is the selected interface font. The folder structure follows the user-provided layout; placeholder files are not implemented features.

The earlier vector/CSV scaffold is archived in `docs/legacy-scaffold/`. Earlier architecture and screen-map notes in `docs/` are historical and need revision for the new template/DLL/TXT structure. Notion links are in `docs/notion-pm.md`; its earlier tasks likewise require reconciliation before implementation.

Design previews are preserved under `jolmerl_frontend/mockups/`:

```sh
python -m http.server 8765 --bind 127.0.0.1 --directory jolmerl_frontend/mockups
```

See the [design rules](jolmerl_frontend/DESIGN_RULES.md), [route and template contract](jolmerl_frontend/TEMPLATE_VARIABLES.md), and [task assignments](doc/TASK_FILE_ASSIGNMENTS.md) for integration work.
