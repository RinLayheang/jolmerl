# Layheang's task details for Notion

On 30 November 2026 each card's **Notes** field in Notion was shortened to a brief summary and file list; the notes from before that are in `NOTION_NOTES_BACKUP.md`. The full sections below are not on the card pages, because Notion refused new blocks (the workspace had used all of its free blocks). If Notion allows new blocks later, paste each card's text after its **Completion** line. Do not change the status, dates or older notes.

---

# Card: [Apply Poppins to frontend mockups](https://app.notion.com/p/415f85a5dff88163b4acc0182a54298f)

## Task

Keep Poppins as the selected font in the JolMerl mockups. This card covers the font choice and mockups only.

- Use Poppins for interface text and book titles in the three mockup files.
- Leave production CSS to the shared-shell task.

## Files

- `jolmerl_frontend/mockups/index.html`
- `jolmerl_frontend/mockups/flows.html`
- `jolmerl_frontend/mockups/fonts.html`

## Done when

The mockups use Poppins. This scope does not mean the production pages are finished.

---

# Card: [Review user/admin flows for DLL-based JolMerl](https://app.notion.com/p/415f85a5dff8814db2f0f3d87e7d51e0)

## Task

Check each user and admin flow, then fix the mockups and write down what is missing.

- User: browse, search, book details, register, log in, log out, read TXT/PDF, resume a page.
- History: delete one, clear all, previous and next book. Playlist: add, remove, previous and next book.
- Admin: dashboard, add, edit and delete a book.
- Extras: custom book, write and post a book, admin stories.
- Check empty, error, sign-in-required, 403 and 404 states.
- Remove the old borrowing and loan screens.

## Files

- `jolmerl_frontend/mockups/flows.html`
- `jolmerl_frontend/mockups/index.html`
- `jolmerl_frontend/TEMPLATE_VARIABLES.md`

## Done when

Every flow above is shown with no borrowing steps, and each review finding and missing screen is written down. Team approval is recorded only if the team gives it.

## Dependencies

Compare with `doc/WEBSITE_WORKFLOW.md` and the Python demo (`jolmerl_frontend/mockups/demo_server.py`).

---

# Card: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Task

Lead the team to agree how Crow routes, templates and core C++ functions connect. `TEMPLATE_VARIABLES.md` holds the proposal.

- Page routes: URL, template and the variables each page gets.
- Form routes: field names, CSRF token, and a 303 redirect after a successful save.
- Book row fields, list fields and partial paths.
- Errors: invalid input shows the form again; wrong role is 403; missing book is 404.
- Per-browser sessions and logout.
- Function names and return values from Liem (Book, Library, including the getter names), An (History, Playlist) and Meas (User, Session, FileManager).

## Files

- `jolmerl_frontend/TEMPLATE_VARIABLES.md`
- `jolmerl_backend/README.md`

## Done when

Each owner has confirmed their function names, inputs and results, the two files show the agreed version, and open decisions are listed.

## Dependencies

Needs answers from Liem, An and Meas. Agreeing a signature does not mean the function is finished.

---

# Card: [Connect frontend to C++ with Crow routes and rendering](https://app.notion.com/p/415f85a5dff8818fae82c765bcf3ccc9)

## Task

Run one Crow server that connects the HTML pages to the team's C++ functions.

- In `main.cpp`, set the template folder and serve `static/` at `/static/`.
- Load saved data at startup with Meas's FileManager functions.
- Give each route file a register function and call it from `main.cpp`.
- Keep handlers thin: read the request, check access, call core code, render the template.
- Do not serve `data/books/` as public files.
- Ask Meas for any build-setting change that is outside your Crow setup.

## Files

- `jolmerl_backend/src/main.cpp`
- `jolmerl_backend/src/routes/` (Auth, Book, Reader, History, Playlist and Admin route files)
- `jolmerl_backend/CMakeLists.txt` (coordinate with Meas)

## Done when

A clean build starts the server, pages and static files load, every route file is registered, and book files cannot be opened by a public static URL.

## Dependencies

Needs the clean build and the agreed route contract. Startup loading needs Meas's FileManager functions.

---

# Card: [Build home/catalog and book-detail templates](https://app.notion.com/p/415f85a5dff88159a5c7dd5590293893)

## Task

Show the real book catalog and one book's details.

- `/`: book cards, search by title or author (`q`), category filter (`category`) and an empty-result message.
- `/book/:id`: title, author, category, year, file type, description and cover.
- Show a 404 error page for a missing book.
- Replace the sample books in `BookRoutes.cpp` with data from Library.
- Add the Read and Add to playlist actions. The playlist action works after Playlist is ready.

## Files

- `jolmerl_frontend/templates/home.html`
- `jolmerl_frontend/templates/book.html`
- `jolmerl_backend/src/routes/BookRoutes.h`
- `jolmerl_backend/src/routes/BookRoutes.cpp`
- `jolmerl_frontend/static/css/pages.css`

## Done when

Both pages show books loaded through Library, search and category filter work, and an empty result and a missing book are handled.

## Dependencies

Needs Liem's Library functions and Meas's catalog loading. `BookRoutes.cpp` must use the same getter names as `Book`.

---

# Card: [Build shared Mustache shell and admin dashboard](https://app.notion.com/p/415f85a5dff881978313c6d3c9fb9eb3)

## Task

Build the layout that pages share, and the admin's main page.

- Header and navigation: Discover, Playlist, Reading History, Write a Book, and Admin for admins only.
- Mark the active page and show Sign in or Log out.
- Footer partial, plus Poppins styles that work on narrow screens and with a keyboard.
- `/admin`: table of books with Add, Edit and Delete actions and an empty state.
- Check the admin role in the route, not only by hiding the link. Visitors go to login; normal users get 403.

## Files

- `jolmerl_frontend/templates/partials/header.html`
- `jolmerl_frontend/templates/partials/footer.html`
- `jolmerl_frontend/templates/admin/dashboard.html`
- `jolmerl_frontend/static/css/base.css`
- `jolmerl_frontend/static/css/components.css`
- `jolmerl_frontend/static/css/pages.css`
- `jolmerl_backend/src/routes/AdminRoutes.h`
- `jolmerl_backend/src/routes/AdminRoutes.cpp`

## Done when

Pages share the same layout, the admin sees the dashboard with the catalog, and a normal user cannot open it.

## Dependencies

Needs the Crow connection task, Meas's admin permission check and sessions, and the book list from Library.

---

# Card: [Build login and registration templates](https://app.notion.com/p/415f85a5dff881b29e01e22e5dd83c61)

## Task

Build the sign-in and register pages and connect them to Meas's account functions.

- `/login`: `username` and `password`. `/register`: `name`, `username` and `password`. Both send the CSRF token.
- On an error, show the form again with a message. Keep the typed name and username, never the password.
- On success, create the session and redirect with 303 to the requested page; otherwise admin to `/admin` and user to `/`.
- `POST /logout` ends the session and returns to Discover.

## Files

- `jolmerl_frontend/templates/login.html`
- `jolmerl_frontend/templates/register.html`
- `jolmerl_frontend/static/css/components.css`
- `jolmerl_backend/src/routes/AuthRoutes.h`
- `jolmerl_backend/src/routes/AuthRoutes.cpp`

## Done when

A new account can register, log in and log out in the browser; wrong or duplicate input shows an error; user and admin reach the correct page.

## Dependencies

Needs Meas's registration, login check and sessions.

---

# Card: [Build admin book form and connect reader/admin pages](https://app.notion.com/p/415f85a5dff881c1809ffc580748edc8)

## Task

Build the add and edit book form and connect the admin actions.

- `/admin/books/new` and `/admin/books/:id/edit`: `title`, `author`, `category`, `year`, `description` and `file`.
- The TXT/PDF file is required for a new book and optional on edit.
- Delete with `POST /admin/books/:id/delete` after a confirmation.
- Show success, validation and permission messages. Check the CSRF token and admin role on every action.
- Read the multipart request in Crow, then pass the data to the core functions.

## Files

- `jolmerl_frontend/templates/admin/book_form.html`
- `jolmerl_frontend/templates/admin/dashboard.html`
- `jolmerl_backend/src/routes/AdminRoutes.h`
- `jolmerl_backend/src/routes/AdminRoutes.cpp`
- `jolmerl_frontend/static/css/pages.css`

## Done when

An admin can add, edit and delete a book, the change stays after a restart, invalid input shows an error, a normal user is blocked, and a user can read the added book page by page.

## Dependencies

Needs the shared dashboard, Liem's upload and book CRUD, Meas's file saving and permission check, and your reader task.

---

# Card: [Build TXT/PDF reader templates and reading routes](https://app.notion.com/p/415f85a5dff8811a8defdfcc6ef57fa2)

## Task

Let a signed-in user read TXT and PDF books.

- `/reader/:id?page=N`: use the requested page; without one, use the saved page or page 1. Keep it between 1 and the last page.
- TXT: show the page text with Previous and Next. Pagination comes from the C++ core.
- PDF: show it in an iframe through `/reader/:id/pdf`, sent as `application/pdf` to signed-in users only.
- Save the requested page to History.
- Send visitors to login and show 404 for a missing book.

## Files

- `jolmerl_frontend/templates/reader.html`
- `jolmerl_frontend/templates/reader_pdf.html`
- `jolmerl_backend/src/routes/ReaderRoutes.h`
- `jolmerl_backend/src/routes/ReaderRoutes.cpp`
- `jolmerl_frontend/static/js/pdf-progress.js` (optional)

## Done when

A user reads a TXT book page by page and opens a PDF, the page resumes when reopened, out-of-range pages are handled, and a visitor cannot get the PDF.

## Dependencies

Needs sessions and safe file reading (Meas), findBook and TXT paging (Liem), and saved-page functions (An).

---

# Card: [Build history and playlist templates](https://app.notion.com/p/415f85a5dff8816bb59ae867ab074dbd)

## Task

Build the Reading History and Playlist pages and their actions.

- `/history`: title, author, saved page, total pages and Resume. Add `POST /history/remove` and `POST /history/clear`.
- `/playlist`: books in order with Read. Add `POST /playlist/add` and `POST /playlist/remove`.
- Reader links carry `source=history` or `source=playlist`, so Previous and Next book follow that list.
- Require sign-in, check the CSRF token and redirect with 303 after a change.
- Show a message when a list is empty.

## Files

- `jolmerl_frontend/templates/history.html`
- `jolmerl_frontend/templates/playlist.html`
- `jolmerl_backend/src/routes/HistoryRoutes.h`
- `jolmerl_backend/src/routes/HistoryRoutes.cpp`
- `jolmerl_backend/src/routes/PlaylistRoutes.h`
- `jolmerl_backend/src/routes/PlaylistRoutes.cpp`
- `jolmerl_backend/src/routes/ReaderRoutes.h`
- `jolmerl_backend/src/routes/ReaderRoutes.cpp`

## Done when

Add, remove, clear, resume, and previous and next book work in the browser, empty lists show correctly, and changes stay after a restart.

## Dependencies

Needs your reader task, An's History and Playlist functions, and Meas's history and playlist saving.
