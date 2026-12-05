# Backup of Layheang's Notion notes before shortening

Copied on 30 November 2026 from the **Notes** field of 10 cards, as plain text. To restore a card, paste its block back into Notes. Text styling (code style and links) is not kept.

## [Apply Poppins to frontend mockups](https://app.notion.com/415f85a5dff88163b4acc0182a54298f)

```text
Rin Layheang. Frontend + Crow connection to C++: own HTML/CSS templates, Crow handlers and rendering. Flow: HTML form → Crow route → teammates' C++ functions → rendered HTML result. Poppins was selected by the user and applied to the UI exploration. Mockups now live under jolmerl_frontend/mockups. Does not mean all production pages are implemented.
Files: jolmerl_frontend/mockups/index.html; jolmerl_frontend/mockups/flows.html; jolmerl_frontend/mockups/fonts.html. See task body for each member's exact responsibility and handoff.

TASK: Use Poppins for interface text and book titles in the three mockup files. Production CSS belongs to the shared-layout task.
DONE WHEN: The mockups use Poppins. This does not mean the production pages are finished.
```

## [Review user/admin flows for DLL-based JolMerl](https://app.notion.com/415f85a5dff8814db2f0f3d87e7d51e0)

```text
Rin Layheang. Frontend + Crow connection to C++: own HTML/CSS templates, Crow handlers and rendering. Flow: HTML form → Crow route → teammates' C++ functions → rendered HTML result. Revise the earlier borrowing-based mockups to show library, TXT/PDF reading, history with delete/clear and back/forward, playlist, and admin CRUD. Include custom/write/stories as extras. Record review findings; approval is not assumed.
Awaiting review (included in In progress in the simplified workflow).
Files: jolmerl_frontend/mockups/flows.html; jolmerl_frontend/mockups/index.html; jolmerl_frontend/TEMPLATE_VARIABLES.md. See task body for each member's exact responsibility and handoff.

TASK: Check user, history, playlist, admin and extra flows, plus empty, error, sign-in, 403 and 404 states. Remove old borrowing screens.
DONE WHEN: Every flow is shown without borrowing steps, and findings and missing screens are written down.
```

## [Agree template variables and form/route contract](https://app.notion.com/415f85a5dff88170bc23f0fb892799fa)

```text
Rin Layheang. Frontend + Crow connection to C++: own HTML/CSS templates, Crow handlers and rendering. Flow: HTML form → Crow route → teammates' C++ functions → rendered HTML result. Rin Layheang (Crow/template contract), with the core team. Agree template variables, routes/forms, errors and per-browser sessions; core owners provide callable methods and data. Everyone. Review jolmerl_frontend/TEMPLATE_VARIABLES.md; agree template context objects, list fields, partial paths, form methods, routes, errors and session behavior. Keep Crow handlers thin: request -> core -> render.
Files: jolmerl_frontend/TEMPLATE_VARIABLES.md; jolmerl_backend/README.md; jolmerl_backend/src/models/Book.h; jolmerl_backend/src/models/Book.cpp; jolmerl_backend/src/ds/History.h; jolmerl_backend/src/ds/History.cpp; jolmerl_backend/src/ds/Playlist.h; jolmerl_backend/src/ds/Playlist.cpp; jolmerl_backend/src/utils/Session.h; jolmerl_backend/src/storage/FileManager.h; jolmerl_backend/src/models/User.h; jolmerl_backend/src/models/Admin.h. See task body for each member's exact responsibility and handoff.

TASK: Lead the team to agree page URLs, form fields, CSRF, redirects, page variables, errors, sessions, and the core function names and return values from Liem, An and Meas.
DONE WHEN: Each owner has confirmed their part, the contract files show the agreed version, and open decisions are listed.
```

## [Build home/catalog and book-detail templates](https://app.notion.com/415f85a5dff88159a5c7dd5590293893)

```text
Rin Layheang. Frontend + Crow connection to C++: own HTML/CSS templates, Crow handlers and rendering. Flow: HTML form → Crow route → teammates' C++ functions → rendered HTML result. Implement book list/search and detail page with add-to-playlist action using proposed context fields. Book list is required for Check 1; connect CRUD-driven data for Check 2. No loan limit or due-date UI is implied by current proposal.
Files: jolmerl_frontend/templates/home.html; jolmerl_frontend/templates/book.html; jolmerl_backend/src/routes/BookRoutes.h; jolmerl_backend/src/routes/BookRoutes.cpp; jolmerl_frontend/static/css/pages.css. See task body for each member's exact responsibility and handoff.

TASK: Search by title or author, filter by category, show book details and a 404 for a missing book. Replace the 3 sample books with Library data; add Read and Add to playlist.
DONE WHEN: Both pages show books from Library; search, filter, empty result and missing book work.
```

## [Build login and registration templates](https://app.notion.com/415f85a5dff881b29e01e22e5dd83c61)

```text
Rin Layheang. Frontend + Crow connection to C++: own HTML/CSS templates, Crow handlers and rendering. Flow: HTML form → Crow route → teammates' C++ functions → rendered HTML result. Implement shared header/footer, Poppins forms and validation/loading/error states. Bind Crow variables and render member/admin destinations; coordinate with auth owner.
Files: jolmerl_frontend/templates/login.html; jolmerl_frontend/templates/register.html; jolmerl_frontend/static/css/components.css; jolmerl_backend/src/routes/AuthRoutes.h; jolmerl_backend/src/routes/AuthRoutes.cpp. See task body for each member's exact responsibility and handoff.

TASK: Build /login and /register with CSRF. On an error, show the form again and never refill the password. On success, create the session and redirect to the requested page; otherwise admin to /admin and user to /. Add logout.
DONE WHEN: A new account can register, log in and log out; wrong or duplicate input shows an error; user and admin reach the correct page.
```

## [Build shared Mustache shell and admin dashboard](https://app.notion.com/415f85a5dff881978313c6d3c9fb9eb3)

```text
Rin Layheang. Frontend + Crow connection to C++: own HTML/CSS templates, Crow handlers and rendering. Flow: HTML form → Crow route → teammates' C++ functions → rendered HTML result. Implement partials/header.html and footer.html, Poppins base/components/pages CSS, user/admin navigation and initial dashboard. Serve templates through Crow rather than a separate SPA/API-only architecture.
Files: jolmerl_frontend/templates/partials/header.html; jolmerl_frontend/templates/partials/footer.html; jolmerl_frontend/templates/admin/dashboard.html; jolmerl_frontend/static/css/base.css; jolmerl_frontend/static/css/components.css; jolmerl_frontend/static/css/pages.css; jolmerl_backend/src/routes/AdminRoutes.h; jolmerl_backend/src/routes/AdminRoutes.cpp. See task body for each member's exact responsibility and handoff.

TASK: Build the shared header, navigation and footer with an active page and Sign in or Log out. Show Admin to admins only. Build the /admin book table with Add, Edit, Delete and an empty state. Check the role in the route.
DONE WHEN: Pages share one layout, the admin sees the catalog, and a normal user gets 403.
```

## [Connect frontend to C++ with Crow routes and rendering](https://app.notion.com/415f85a5dff8818fae82c765bcf3ccc9)

```text
Rin Layheang. Frontend + Crow connection to C++: own HTML/CSS templates, Crow handlers and rendering. Flow: HTML form → Crow route → teammates' C++ functions → rendered HTML result. Rin Layheang (frontend and Crow). Requires repaired toolchain and actual Crow/Asio dependencies. Render sibling frontend templates, serve /static assets, load data at startup and register feature routes.
Waiting on prerequisites (previously Blocked); see task details.
User clarification: Rin owns Crow server setup, routes and Mustache/static serving. Meas retains File I/O, authentication core and User/Admin models.
Files: jolmerl_backend/src/main.cpp; jolmerl_backend/src/routes/AuthRoutes.h; jolmerl_backend/src/routes/AuthRoutes.cpp; jolmerl_backend/src/routes/BookRoutes.h; jolmerl_backend/src/routes/BookRoutes.cpp; jolmerl_backend/src/routes/ReaderRoutes.h; jolmerl_backend/src/routes/ReaderRoutes.cpp; jolmerl_backend/src/routes/HistoryRoutes.h; jolmerl_backend/src/routes/HistoryRoutes.cpp; jolmerl_backend/src/routes/PlaylistRoutes.h; jolmerl_backend/src/routes/PlaylistRoutes.cpp; jolmerl_backend/src/routes/AdminRoutes.h; jolmerl_backend/src/routes/AdminRoutes.cpp; jolmerl_backend/external/crow_all.h; jolmerl_backend/external/asio/; jolmerl_backend/CMakeLists.txt; jolmerl_backend/src/storage/FileManager.h; jolmerl_backend/src/storage/FileManager.cpp; jolmerl_backend/README.md. See task body for each member's exact responsibility and handoff.

TASK: In main.cpp set the template folder, serve /static/, load data with FileManager and register every route file. Keep handlers thin. Do not serve data/books publicly.
DONE WHEN: A clean build starts the server, pages and static files load, all routes are registered, and book files have no public URL.
```

## [Build admin book form and connect reader/admin pages](https://app.notion.com/415f85a5dff881c1809ffc580748edc8)

```text
Rin Layheang. Frontend + Crow connection to C++: own HTML/CSS templates, Crow handlers and rendering. Flow: HTML form → Crow route → teammates' C++ functions → rendered HTML result. Implement admin/book_form.html for upload/edit and connect real catalog actions. Complete reader and admin-page states; demonstrate admin adds a book and user reads page by page.
Files: jolmerl_frontend/templates/admin/book_form.html; jolmerl_frontend/templates/admin/dashboard.html; jolmerl_backend/src/routes/AdminRoutes.h; jolmerl_backend/src/routes/AdminRoutes.cpp; jolmerl_frontend/static/css/pages.css. See task body for each member's exact responsibility and handoff.

TASK: Add and edit form: title, author, category, year, description and TXT/PDF file (required only for a new book). Add delete with confirmation. Check CSRF and admin role; show success and error messages.
DONE WHEN: Admin add, edit and delete work and stay after restart; bad input shows an error; a normal user is blocked.
```

## [Build TXT/PDF reader templates and reading routes](https://app.notion.com/415f85a5dff8811a8defdfcc6ef57fa2)

```text
Rin Layheang. Frontend + Crow connection to C++: own HTML/CSS templates, Crow handlers and rendering. Flow: HTML form → Crow route → teammates' C++ functions → rendered HTML result. TXT pagination is provided by C++; render previous/next page and saved position. Display PDF via authorized URL in iframe; do not claim automatic native PDF page tracking. Coordinate with backend and History owners. Demo user reads a book page by page.
Files: jolmerl_frontend/templates/reader.html; jolmerl_frontend/templates/reader_pdf.html; jolmerl_backend/src/routes/ReaderRoutes.h; jolmerl_backend/src/routes/ReaderRoutes.cpp; jolmerl_frontend/static/js/pdf-progress.js; jolmerl_backend/src/models/Book.h; jolmerl_backend/src/models/Book.cpp; jolmerl_backend/src/storage/FileManager.h; jolmerl_backend/src/storage/FileManager.cpp; jolmerl_backend/src/ds/History.h; jolmerl_backend/src/ds/History.cpp. See task body for each member's exact responsibility and handoff.

TASK: /reader/:id uses the requested page, else the saved page or 1, kept in range. TXT has Previous and Next; PDF loads in an iframe for signed-in users only. Save the page to History. Missing book is 404.
DONE WHEN: TXT and PDF open, the page resumes, bad page numbers are handled, and a visitor cannot get the PDF.
```

## [Build history and playlist templates](https://app.notion.com/415f85a5dff8816bb59ae867ab074dbd)

```text
Rin Layheang. Frontend + Crow connection to C++: own HTML/CSS templates, Crow handlers and rendering. Flow: HTML form → Crow route → teammates' C++ functions → rendered HTML result. Implement history.html delete-one/clear-all/resume/back-forward and playlist.html add/remove/next-previous. Bind template variables to DLL behavior and verify empty states.
Files: jolmerl_frontend/templates/history.html; jolmerl_frontend/templates/playlist.html; jolmerl_backend/src/routes/HistoryRoutes.h; jolmerl_backend/src/routes/HistoryRoutes.cpp; jolmerl_backend/src/routes/PlaylistRoutes.h; jolmerl_backend/src/routes/PlaylistRoutes.cpp; jolmerl_backend/src/routes/ReaderRoutes.h; jolmerl_backend/src/routes/ReaderRoutes.cpp. See task body for each member's exact responsibility and handoff.

TASK: History shows saved page, Resume, remove one and clear all. Playlist shows books in order with add, remove and Read. Reader links keep source=history or playlist. Require sign-in and CSRF.
DONE WHEN: All actions and previous/next book work, empty lists show a message, and changes stay after restart.
```
