# E-Library / JolMerl term project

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

Open index.html for the earlier sample UI, flows.html for the earlier flow exploration, or fonts.html for the font comparison. Those references still include earlier borrowing scope and have not been redesigned for playlist/custom-book/writing workflows.
