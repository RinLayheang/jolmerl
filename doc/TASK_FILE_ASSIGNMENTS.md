# JolMerl task and file assignments

Updated 12 November 2026. Paths are relative to the repository root. This guide matches the current Notion tasks and requested frontend/backend structure; it does not claim their implementations are finished.

Rin owns frontend and all Crow adapters, following the clarification already recorded on the board. Liem owns Book/Library. An owns History/Playlist. Meas owns User/Admin, sessions, storage and build setup. Admin.h and Admin.cpp belong in jolmerl_backend/src/models/.

Shared-file rule: request changes through the file owner. Routes parse requests, check access, call core/storage interfaces and render templates. DLLs remain independent of Crow. Meas maintains FileManager filesystem behavior; Liem supplies catalog behavior. No member should implement another owner's shared file independently.

## Prepare topic-talk slides, flowchart and page mockups

[Notion task](https://app.notion.com/p/415f85a5dff881e78107f8b0335e4267) · Topic talk · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/mockups/index.html`, `jolmerl_frontend/mockups/flows.html`, `jolmerl_frontend/mockups/fonts.html`. Prepare visual flow/mockup evidence and combine team slides.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`, `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/tests/test_library.cpp`. Explain/demonstrate Book, Library DLL and catalog CRUD.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`, `jolmerl_backend/tests/test_history.cpp`, `jolmerl_backend/tests/test_playlist.cpp`. Explain/demonstrate DLL links, back/forward, resume, playlist and cleanup.
- **Meas Sokpisey**: `jolmerl_backend/CMakeLists.txt`, `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/User.cpp`, `jolmerl_backend/src/models/Admin.h`, `jolmerl_backend/src/models/Admin.cpp`, `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/src/utils/StringUtils.h`, `jolmerl_backend/src/utils/Session.h`, `jolmerl_backend/README.md`. Explain/demonstrate OOP, auth, sessions, file persistence and reproducible build.

Shared slides/report are documentation deliverables under doc/; their filenames are not fixed by the supplied structure. Use the proposal at doc/JolMerl_Project_Proposal 1.md. This task requires a concept/mockup talk, not finished implementation.

Prerequisites: Coordinate shared signatures and preserve the existing milestone.

## Review user/admin flows for DLL-based JolMerl

[Notion task](https://app.notion.com/p/415f85a5dff8814db2f0f3d87e7d51e0) · Topic talk · Existing status: In progress

- **Rin Layheang**: `jolmerl_frontend/mockups/flows.html`, `jolmerl_frontend/mockups/index.html`, `jolmerl_frontend/TEMPLATE_VARIABLES.md`. Review and revise current user/admin flows; record concrete review findings and missing states.

Prerequisites: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Apply Poppins to frontend mockups

[Notion task](https://app.notion.com/p/415f85a5dff88163b4acc0182a54298f) · Topic talk · Existing status: Completed

- **Rin Layheang**: `jolmerl_frontend/mockups/index.html`, `jolmerl_frontend/mockups/flows.html`, `jolmerl_frontend/mockups/fonts.html`. Maintain the selected Poppins mockup styling; production CSS is covered by the shared-shell task.

Preserve existing Completed status for the font-selection/mockup scope only.

Prerequisites: Coordinate shared signatures and preserve the existing milestone.

## Implement encapsulated User and Admin inheritance

[Notion task](https://app.notion.com/p/415f85a5dff88111bc28ccb73e88a303) · Check 1 · Existing status: To do

- **Meas Sokpisey**: `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/User.cpp`, `jolmerl_backend/src/models/Admin.h`, `jolmerl_backend/src/models/Admin.cpp`. Implement encapsulated account data, role behavior and Admin : public User.

Prerequisites: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Implement History node ownership and insertion

[Notion task](https://app.notion.com/p/415f85a5dff881328141f84a6d418a77) · Check 1 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/tests/test_history.cpp`. Implement and test this History operation; return book IDs/pages through the agreed interface.

History owns nodes and cursor behavior. It must remain usable without Crow; route orchestration invokes FileManager after successful mutations.

Prerequisites: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Implement Library::addBook()

[Notion task](https://app.notion.com/p/415f85a5dff8814b9dafc38c1053314a) · Check 1 · Existing status: To do

- **Liem Sievthing**: `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/tests/test_library.cpp`. Implement the named Library operation and its forward/backward boundary tests.

Prerequisites: [Define Book constructors and private-field accessors](https://app.notion.com/p/415f85a5dff881a0bd18f42c251cfa30)

## Implement Library::findBook()

[Notion task](https://app.notion.com/p/415f85a5dff88152b52ef8b7206f31e8) · Check 1 · Existing status: To do

- **Liem Sievthing**: `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/tests/test_library.cpp`. Implement the named Library operation and its forward/backward boundary tests.

Prerequisites: [Define Book constructors and private-field accessors](https://app.notion.com/p/415f85a5dff881a0bd18f42c251cfa30)

## Implement Library cleanup and DLL console tests

[Notion task](https://app.notion.com/p/415f85a5dff88156a94afd2fc3d3b2b3) · Check 1 · Existing status: To do

- **Liem Sievthing**: `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/tests/test_library.cpp`. Define node ownership, destructor and copy/move policy; test CRUD and traversal.
- **Meas Sokpisey**: `jolmerl_backend/CMakeLists.txt`. Register the standalone Library test target without Crow.

Prerequisites: [Implement Library::addBook()](https://app.notion.com/p/415f85a5dff8814b9dafc38c1053314a); [Implement Library::findBook()](https://app.notion.com/p/415f85a5dff88152b52ef8b7206f31e8); [Implement Library::updateBook()](https://app.notion.com/p/415f85a5dff88162b8c4cbcb50958e8d); [Implement Library::deleteBook()](https://app.notion.com/p/415f85a5dff881c2b59ff87293cfcbcf)

## Define TXT field parsing and escaping helpers

[Notion task](https://app.notion.com/p/415f85a5dff88158a7ddf720b29c8bcc) · Check 1 · Existing status: To do

- **Meas Sokpisey**: `jolmerl_backend/src/utils/StringUtils.h`, `jolmerl_backend/README.md`. Implement pipe-delimited parsing/escaping and document record layouts and malformed-input behavior.

Prerequisites: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Implement FileManager catalog load/save

[Notion task](https://app.notion.com/p/415f85a5dff8815b8629f02f3da62fe3) · Check 1 · Existing status: To do

- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/data/books.txt`. Load/save Book metadata through Library's public interface; preserve valid data on failure.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`, `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`. Supply metadata and traversal interfaces; coordinate changes with Meas.

Prerequisites: [Define TXT field parsing and escaping helpers](https://app.notion.com/p/415f85a5dff88158a7ddf720b29c8bcc); [Implement Library::addBook()](https://app.notion.com/p/415f85a5dff8814b9dafc38c1053314a); [Implement Library::findBook()](https://app.notion.com/p/415f85a5dff88152b52ef8b7206f31e8); [Define Book constructors and private-field accessors](https://app.notion.com/p/415f85a5dff881a0bd18f42c251cfa30)

## Implement admin permission checks

[Notion task](https://app.notion.com/p/415f85a5dff88161b457c60f2b6db67d) · Check 1 · Existing status: To do

- **Meas Sokpisey**: `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/User.cpp`, `jolmerl_backend/src/models/Admin.h`, `jolmerl_backend/src/models/Admin.cpp`. Expose server-side role/permission results to core operations.
- **Rin Layheang**: `jolmerl_backend/src/routes/AdminRoutes.h`, `jolmerl_backend/src/routes/AdminRoutes.cpp`. Enforce permission results before any protected HTTP action.

Prerequisites: [Implement encapsulated User and Admin inheritance](https://app.notion.com/p/415f85a5dff88111bc28ccb73e88a303); [Implement per-browser sessions and logout](https://app.notion.com/p/415f85a5dff88176bb85c2f89ad6ee70)

## Implement Library::updateBook()

[Notion task](https://app.notion.com/p/415f85a5dff88162b8c4cbcb50958e8d) · Check 1 · Existing status: To do

- **Liem Sievthing**: `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/tests/test_library.cpp`. Implement the named Library operation and its forward/backward boundary tests.

Prerequisites: [Define Book constructors and private-field accessors](https://app.notion.com/p/415f85a5dff881a0bd18f42c251cfa30)

## Repair assembler and run a clean CMake build

[Notion task](https://app.notion.com/p/415f85a5dff8816b8d71e6229eaa7d98) · Check 1 · Existing status: To do

- **Meas Sokpisey**: `jolmerl_backend/CMakeLists.txt`, `jolmerl_backend/README.md`, `jolmerl_backend/.gitignore`. Repair local compiler/assembler setup; document reproducible build and test commands and maintain ignored runtime/build paths.

Compiler installation/PATH changes are environment setup, not a new repository source file. Coordinate CMake edits with Rin's Crow integration.

Prerequisites: Coordinate shared signatures and preserve the existing milestone.

## Implement per-browser sessions and logout

[Notion task](https://app.notion.com/p/415f85a5dff88176bb85c2f89ad6ee70) · Check 1 · Existing status: To do

- **Meas Sokpisey**: `jolmerl_backend/src/utils/Session.h`. Implement opaque per-browser session storage, lookup and revocation.
- **Rin Layheang**: `jolmerl_backend/src/routes/AuthRoutes.h`, `jolmerl_backend/src/routes/AuthRoutes.cpp`. Set/read session cookies and call session revocation on logout.

Prerequisites: [Implement encapsulated User and Admin inheritance](https://app.notion.com/p/415f85a5dff88111bc28ccb73e88a303); [Implement login verification core](https://app.notion.com/p/415f85a5dff881c9a4aceea5b12bcdd5); [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Implement FileManager user load/save

[Notion task](https://app.notion.com/p/415f85a5dff88189a68ee9c45b7ad4a7) · Check 1 · Existing status: To do

- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/data/users.txt`. Persist IDs, usernames, password hashes and roles.

Prerequisites: [Implement encapsulated User and Admin inheritance](https://app.notion.com/p/415f85a5dff88111bc28ccb73e88a303); [Define TXT field parsing and escaping helpers](https://app.notion.com/p/415f85a5dff88158a7ddf720b29c8bcc)

## Define Book constructors and private-field accessors

[Notion task](https://app.notion.com/p/415f85a5dff881a0bd18f42c251cfa30) · Check 1 · Existing status: To do

- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`. Define validated Book metadata and private accessors.

Prerequisites: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Implement account registration core

[Notion task](https://app.notion.com/p/415f85a5dff881bfbb3ffc6b8f7a4782) · Check 1 · Existing status: To do

- **Meas Sokpisey**: `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/User.cpp`, `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Implement validated registration, duplicate rejection, password hashing and account persistence.
- **Rin Layheang**: `jolmerl_backend/src/routes/AuthRoutes.h`, `jolmerl_backend/src/routes/AuthRoutes.cpp`. Adapt register requests and core errors to the registration template.

Prerequisites: [Implement encapsulated User and Admin inheritance](https://app.notion.com/p/415f85a5dff88111bc28ccb73e88a303); [Implement FileManager user load/save](https://app.notion.com/p/415f85a5dff88189a68ee9c45b7ad4a7); [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Implement Library::deleteBook()

[Notion task](https://app.notion.com/p/415f85a5dff881c2b59ff87293cfcbcf) · Check 1 · Existing status: To do

- **Liem Sievthing**: `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/tests/test_library.cpp`. Implement the named Library operation and its forward/backward boundary tests.

Prerequisites: [Define Book constructors and private-field accessors](https://app.notion.com/p/415f85a5dff881a0bd18f42c251cfa30)

## Implement login verification core

[Notion task](https://app.notion.com/p/415f85a5dff881c9a4aceea5b12bcdd5) · Check 1 · Existing status: To do

- **Meas Sokpisey**: `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/User.cpp`, `jolmerl_backend/src/utils/Session.h`. Verify credentials and return identity/role; keep HTTP details outside core.
- **Rin Layheang**: `jolmerl_backend/src/routes/AuthRoutes.h`, `jolmerl_backend/src/routes/AuthRoutes.cpp`. Handle login request, template errors and successful session creation.

Prerequisites: [Implement encapsulated User and Admin inheritance](https://app.notion.com/p/415f85a5dff88111bc28ccb73e88a303); [Implement FileManager user load/save](https://app.notion.com/p/415f85a5dff88189a68ee9c45b7ad4a7); [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Add standalone History DLL console tests

[Notion task](https://app.notion.com/p/415f85a5dff881e481fec7dcd29dcee0) · Check 1 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/tests/test_history.cpp`, `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`. Test insertion, traversal, empty/single/multiple nodes and cleanup.
- **Meas Sokpisey**: `jolmerl_backend/CMakeLists.txt`. Register standalone History tests without Crow.

Prerequisites: [Implement History node ownership and insertion](https://app.notion.com/p/415f85a5dff881328141f84a6d418a77); [Repair assembler and run a clean CMake build](https://app.notion.com/p/415f85a5dff8816b8d71e6229eaa7d98)

## Implement per-user history and playlist load/save

[Notion task](https://app.notion.com/p/415f85a5dff881e69a40c33df6da8bc5) · Check 1 · Existing status: To do

- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/data/history/`, `jolmerl_backend/data/playlist/`. Load/save each user's ordered history, reading positions and playlist; create runtime files as needed.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`. Supply safe iteration/reconstruction interfaces without exposing node ownership.

Playlist round-trip completion also depends on the Playlist foundation/add operation; history persistence can be delivered first for Check 1.

Prerequisites: [Define TXT field parsing and escaping helpers](https://app.notion.com/p/415f85a5dff88158a7ddf720b29c8bcc); [Implement History node ownership and insertion](https://app.notion.com/p/415f85a5dff881328141f84a6d418a77)

## Build home/catalog and book-detail templates

[Notion task](https://app.notion.com/p/415f85a5dff88159a5c7dd5590293893) · Check 1 · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/home.html`, `jolmerl_frontend/templates/book.html`, `jolmerl_backend/src/routes/BookRoutes.h`, `jolmerl_backend/src/routes/BookRoutes.cpp`, `jolmerl_frontend/static/css/pages.css`. Implement catalog/search/details rendering and add-to-playlist action UI; delegate catalog lookup to Library.

Playlist action integration follows task Implement Playlist::addBook(); catalog display is still a Check 1 deliverable.

Prerequisites: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa); [Set up Crow routes and render templates](https://app.notion.com/p/415f85a5dff8818fae82c765bcf3ccc9); [Implement Library::addBook()](https://app.notion.com/p/415f85a5dff8814b9dafc38c1053314a); [Implement Library::findBook()](https://app.notion.com/p/415f85a5dff88152b52ef8b7206f31e8)

## Agree template variables and form/route contract

[Notion task](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa) · Check 1 · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/TEMPLATE_VARIABLES.md`, `jolmerl_backend/README.md`. Lead agreement on routes, methods, contexts, list fields, errors and session contract.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`. Agree Book fields and Library result shapes.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`. Agree history/playlist and page/navigation result shapes.
- **Meas Sokpisey**: `jolmerl_backend/src/utils/Session.h`, `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/Admin.h`. Agree auth, permission, session and persistence signatures.

Header signatures are interface agreement, not evidence that implementation is finished.

Prerequisites: Coordinate shared signatures and preserve the existing milestone.

## Create frontend/backend structure and skeletons

[Notion task](https://app.notion.com/p/415f85a5dff88172bf0ff2bfbcf69df7) · Check 1 · Existing status: Completed

- **Rin Layheang**: `jolmerl_frontend/templates/`, `jolmerl_frontend/static/`, `jolmerl_frontend/mockups/`, `jolmerl_frontend/TEMPLATE_VARIABLES.md`. Maintain frontend/Crow structure.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`, `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/tests/test_library.cpp`. Maintain Book/Library skeletons.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`, `jolmerl_backend/tests/test_history.cpp`, `jolmerl_backend/tests/test_playlist.cpp`. Maintain History/Playlist skeletons.
- **Meas Sokpisey**: `jolmerl_backend/CMakeLists.txt`, `jolmerl_backend/.gitignore`, `jolmerl_backend/README.md`, `jolmerl_backend/src/models/`, `jolmerl_backend/src/storage/`, `jolmerl_backend/src/utils/`, `jolmerl_backend/data/`. Maintain build/core/storage skeletons and runtime folders.

Existing Completed status refers to folder/skeleton creation only. Admin.h and Admin.cpp belong inside src/models/, alongside Book and User.

Prerequisites: Coordinate shared signatures and preserve the existing milestone.

## Set up Crow routes and render templates

[Notion task](https://app.notion.com/p/415f85a5dff8818fae82c765bcf3ccc9) · Check 1 · Existing status: To do

- **Rin Layheang**: `jolmerl_backend/src/main.cpp`, `jolmerl_backend/src/routes/AuthRoutes.h`, `jolmerl_backend/src/routes/AuthRoutes.cpp`, `jolmerl_backend/src/routes/BookRoutes.h`, `jolmerl_backend/src/routes/BookRoutes.cpp`, `jolmerl_backend/src/routes/ReaderRoutes.h`, `jolmerl_backend/src/routes/ReaderRoutes.cpp`, `jolmerl_backend/src/routes/HistoryRoutes.h`, `jolmerl_backend/src/routes/HistoryRoutes.cpp`, `jolmerl_backend/src/routes/PlaylistRoutes.h`, `jolmerl_backend/src/routes/PlaylistRoutes.cpp`, `jolmerl_backend/src/routes/AdminRoutes.h`, `jolmerl_backend/src/routes/AdminRoutes.cpp`, `jolmerl_backend/external/crow_all.h`, `jolmerl_backend/external/asio/`, `jolmerl_backend/CMakeLists.txt`. Install real Crow/Asio dependencies; configure template/static roots; start server, load data via FileManager, register thin feature routes.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/README.md`. Supply startup load interfaces and coordinate build configuration.

Rin owns every Crow route adapter. Core owners provide callable methods. Do not serve data/books as public static files.

Prerequisites: [Repair assembler and run a clean CMake build](https://app.notion.com/p/415f85a5dff8816b8d71e6229eaa7d98); [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Build shared Mustache shell and admin dashboard

[Notion task](https://app.notion.com/p/415f85a5dff881978313c6d3c9fb9eb3) · Check 1 · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/partials/header.html`, `jolmerl_frontend/templates/partials/footer.html`, `jolmerl_frontend/templates/admin/dashboard.html`, `jolmerl_frontend/static/css/base.css`, `jolmerl_frontend/static/css/components.css`, `jolmerl_frontend/static/css/pages.css`, `jolmerl_backend/src/routes/AdminRoutes.h`, `jolmerl_backend/src/routes/AdminRoutes.cpp`. Implement shared Poppins shell/navigation and render admin dashboard context.

Prerequisites: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa); [Set up Crow routes and render templates](https://app.notion.com/p/415f85a5dff8818fae82c765bcf3ccc9)

## Build login and registration templates

[Notion task](https://app.notion.com/p/415f85a5dff881b29e01e22e5dd83c61) · Check 1 · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/login.html`, `jolmerl_frontend/templates/register.html`, `jolmerl_frontend/static/css/components.css`, `jolmerl_backend/src/routes/AuthRoutes.h`, `jolmerl_backend/src/routes/AuthRoutes.cpp`. Implement auth forms and render validation/errors through the agreed auth routes.

Prerequisites: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa); [Set up Crow routes and render templates](https://app.notion.com/p/415f85a5dff8818fae82c765bcf3ccc9); [Implement account registration core](https://app.notion.com/p/415f85a5dff881bfbb3ffc6b8f7a4782); [Implement login verification core](https://app.notion.com/p/415f85a5dff881c9a4aceea5b12bcdd5)

## Implement History::remove()

[Notion task](https://app.notion.com/p/415f85a5dff8811e8cded534bfca366b) · Check 2 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/tests/test_history.cpp`. Implement and test this History operation; return book IDs/pages through the agreed interface.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Provide per-user history save/load; coordinate changes through the storage owner.

History owns nodes and cursor behavior. It must remain usable without Crow; route orchestration invokes FileManager after successful mutations.

Prerequisites: [Implement History node ownership and insertion](https://app.notion.com/p/415f85a5dff881328141f84a6d418a77); [Implement per-user history and playlist load/save](https://app.notion.com/p/415f85a5dff881e69a40c33df6da8bc5)

## Implement History::clear()

[Notion task](https://app.notion.com/p/415f85a5dff8814b98b3f3025ccd866c) · Check 2 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/tests/test_history.cpp`. Implement and test this History operation; return book IDs/pages through the agreed interface.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Provide per-user history save/load; coordinate changes through the storage owner.

History owns nodes and cursor behavior. It must remain usable without Crow; route orchestration invokes FileManager after successful mutations.

Prerequisites: [Implement History node ownership and insertion](https://app.notion.com/p/415f85a5dff881328141f84a6d418a77); [Implement per-user history and playlist load/save](https://app.notion.com/p/415f85a5dff881e69a40c33df6da8bc5)

## Implement validated TXT/PDF upload storage

[Notion task](https://app.notion.com/p/415f85a5dff8816aa631f1cc8caa40bd) · Check 2 · Existing status: To do

- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`, `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`. Own upload metadata validation, Book IDs, type/page metadata and catalog registration.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/data/books/`. Own filesystem validation, safe destination names, TXT/PDF copying and failed-write handling.
- **Rin Layheang**: `jolmerl_backend/src/routes/AdminRoutes.h`, `jolmerl_backend/src/routes/AdminRoutes.cpp`. Own multipart request adapter and return success/error to the form.

FileManager.cpp/.h remains Meas's file ownership. Liem calls its API rather than independently rewriting storage. Publish signatures before integration.

Prerequisites: [Define Book constructors and private-field accessors](https://app.notion.com/p/415f85a5dff881a0bd18f42c251cfa30); [Implement FileManager catalog load/save](https://app.notion.com/p/415f85a5dff8815b8629f02f3da62fe3); [Implement admin permission checks](https://app.notion.com/p/415f85a5dff88161b457c60f2b6db67d); [Set up Crow routes and render templates](https://app.notion.com/p/415f85a5dff8818fae82c765bcf3ccc9)

## Connect admin Book CRUD to FileManager

[Notion task](https://app.notion.com/p/415f85a5dff881a291a8d7090a5472cd) · Check 2 · Existing status: To do

- **Liem Sievthing**: `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`. Own validated add/edit/delete catalog behavior and deletion policy.
- **Meas Sokpisey**: `jolmerl_backend/src/models/Admin.h`, `jolmerl_backend/src/models/Admin.cpp`, `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Own Admin methods, permission checks and persistence implementation.
- **Rin Layheang**: `jolmerl_backend/src/routes/AdminRoutes.h`, `jolmerl_backend/src/routes/AdminRoutes.cpp`. Connect HTTP actions to agreed Admin/Library methods and render errors.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`. Define cleanup or skip behavior for references to deleted books.

Admin.h/.cpp remains Meas's ownership; Liem owns catalog behavior. Coordinate shared-file edits rather than assigning the same implementation to two people.

Prerequisites: [Implement validated TXT/PDF upload storage](https://app.notion.com/p/415f85a5dff8816aa631f1cc8caa40bd); [Implement admin permission checks](https://app.notion.com/p/415f85a5dff88161b457c60f2b6db67d); [Implement Library::updateBook()](https://app.notion.com/p/415f85a5dff88162b8c4cbcb50958e8d); [Implement Library::deleteBook()](https://app.notion.com/p/415f85a5dff881c2b59ff87293cfcbcf)

## Implement History::addOrUpdate() and updatePage()

[Notion task](https://app.notion.com/p/415f85a5dff881b1ba5cf246a2964267) · Check 2 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/tests/test_history.cpp`. Implement and test this History operation; return book IDs/pages through the agreed interface.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Provide per-user history save/load; coordinate changes through the storage owner.

History owns nodes and cursor behavior. It must remain usable without Crow; route orchestration invokes FileManager after successful mutations.

Prerequisites: [Implement History node ownership and insertion](https://app.notion.com/p/415f85a5dff881328141f84a6d418a77); [Implement per-user history and playlist load/save](https://app.notion.com/p/415f85a5dff881e69a40c33df6da8bc5)

## Build admin book form and connect reader/admin pages

[Notion task](https://app.notion.com/p/415f85a5dff881c1809ffc580748edc8) · Check 2 · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/admin/book_form.html`, `jolmerl_frontend/templates/admin/dashboard.html`, `jolmerl_backend/src/routes/AdminRoutes.h`, `jolmerl_backend/src/routes/AdminRoutes.cpp`, `jolmerl_frontend/static/css/pages.css`. Implement upload/edit/delete forms and success/validation/permission states; integrate the reader through its dedicated task.

ReaderRoutes and reader templates are implemented in the dedicated TXT/PDF reader task; this task demonstrates their integration rather than duplicating it.

Prerequisites: [Build shared Mustache shell and admin dashboard](https://app.notion.com/p/415f85a5dff881978313c6d3c9fb9eb3); [Implement validated TXT/PDF upload storage](https://app.notion.com/p/415f85a5dff8816aa631f1cc8caa40bd); [Connect admin Book CRUD to FileManager](https://app.notion.com/p/415f85a5dff881a291a8d7090a5472cd); [Build TXT/PDF reader templates and reading routes](https://app.notion.com/p/415f85a5dff8811a8defdfcc6ef57fa2)

## Build TXT/PDF reader templates and reading routes

[Notion task](https://app.notion.com/p/415f85a5dff8811a8defdfcc6ef57fa2) · Check 2 · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/reader.html`, `jolmerl_frontend/templates/reader_pdf.html`, `jolmerl_backend/src/routes/ReaderRoutes.h`, `jolmerl_backend/src/routes/ReaderRoutes.cpp`, `jolmerl_frontend/static/js/pdf-progress.js`. Render reading pages, validate requested page/navigation parameters and serve authenticated PDF URLs. Keep pdf-progress.js optional.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`. Provide a pure C++ TXT page-count/content interface using the agreed pagination rule.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Provide safe book-content reads and controlled file-path resolution.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`. Provide saved-page update/resume APIs; back/forward integration follows Check 3.

TXT pagination belongs in the Book core interface, not duplicated in Crow handlers. Native PDF iframe scrolling does not automatically report the viewed page; agree an explicit page-save control or viewer integration.

Prerequisites: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa); [Set up Crow routes and render templates](https://app.notion.com/p/415f85a5dff8818fae82c765bcf3ccc9); [Implement validated TXT/PDF upload storage](https://app.notion.com/p/415f85a5dff8816aa631f1cc8caa40bd); [Implement History::addOrUpdate() and updatePage()](https://app.notion.com/p/415f85a5dff881b1ba5cf246a2964267)

## Test Playlist cleanup and reload

[Notion task](https://app.notion.com/p/415f85a5dff8810387c5f22b44708224) · Check 3 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`, `jolmerl_backend/tests/test_playlist.cpp`. Implement and test playlist links, ownership, cursor and the operation named in this task.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/CMakeLists.txt`. Provide per-user persistence; register the standalone Playlist test target for cleanup/reload tests.

Playlist stores book IDs. Keep file writes in FileManager, with mutations and saves coordinated by the calling route.

Prerequisites: [Implement Playlist::addBook()](https://app.notion.com/p/415f85a5dff881cd9cc6cdc4ac37f918); [Implement per-user history and playlist load/save](https://app.notion.com/p/415f85a5dff881e69a40c33df6da8bc5)

## Implement Playlist::next() and previous()

[Notion task](https://app.notion.com/p/415f85a5dff881089af9e3284cf0270a) · Check 3 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`, `jolmerl_backend/tests/test_playlist.cpp`. Implement and test playlist links, ownership, cursor and the operation named in this task.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Provide per-user persistence; register the standalone Playlist test target for cleanup/reload tests.

Playlist stores book IDs. Keep file writes in FileManager, with mutations and saves coordinated by the calling route.

Prerequisites: [Implement Playlist::addBook()](https://app.notion.com/p/415f85a5dff881cd9cc6cdc4ac37f918); [Implement per-user history and playlist load/save](https://app.notion.com/p/415f85a5dff881e69a40c33df6da8bc5)

## Implement Playlist::removeBook()

[Notion task](https://app.notion.com/p/415f85a5dff88125819dc22b28ab8cd5) · Check 3 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`, `jolmerl_backend/tests/test_playlist.cpp`. Implement and test playlist links, ownership, cursor and the operation named in this task.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Provide per-user persistence; register the standalone Playlist test target for cleanup/reload tests.

Playlist stores book IDs. Keep file writes in FileManager, with mutations and saves coordinated by the calling route.

Prerequisites: [Implement Playlist::addBook()](https://app.notion.com/p/415f85a5dff881cd9cc6cdc4ac37f918); [Implement per-user history and playlist load/save](https://app.notion.com/p/415f85a5dff881e69a40c33df6da8bc5)

## Implement History::previousBook()

[Notion task](https://app.notion.com/p/415f85a5dff881768e47fd77e51f9ace) · Check 3 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/tests/test_history.cpp`. Implement and test this History operation; return book IDs/pages through the agreed interface.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Provide per-user history save/load; coordinate changes through the storage owner.

History owns nodes and cursor behavior. It must remain usable without Crow; route orchestration invokes FileManager after successful mutations.

Prerequisites: [Implement History node ownership and insertion](https://app.notion.com/p/415f85a5dff881328141f84a6d418a77); [Implement per-user history and playlist load/save](https://app.notion.com/p/415f85a5dff881e69a40c33df6da8bc5)

## Implement saved-page resume lookup

[Notion task](https://app.notion.com/p/415f85a5dff881a496b4e8b496f99eb4) · Check 3 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/tests/test_history.cpp`. Implement and test this History operation; return book IDs/pages through the agreed interface.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Provide per-user history save/load; coordinate changes through the storage owner.

History owns nodes and cursor behavior. It must remain usable without Crow; route orchestration invokes FileManager after successful mutations.

Prerequisites: [Implement History node ownership and insertion](https://app.notion.com/p/415f85a5dff881328141f84a6d418a77); [Implement per-user history and playlist load/save](https://app.notion.com/p/415f85a5dff881e69a40c33df6da8bc5)

## Implement History::nextBook()

[Notion task](https://app.notion.com/p/415f85a5dff881a5804dc82a342165b3) · Check 3 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/tests/test_history.cpp`. Implement and test this History operation; return book IDs/pages through the agreed interface.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Provide per-user history save/load; coordinate changes through the storage owner.

History owns nodes and cursor behavior. It must remain usable without Crow; route orchestration invokes FileManager after successful mutations.

Prerequisites: [Implement History node ownership and insertion](https://app.notion.com/p/415f85a5dff881328141f84a6d418a77); [Implement per-user history and playlist load/save](https://app.notion.com/p/415f85a5dff881e69a40c33df6da8bc5)

## Implement Playlist::addBook()

[Notion task](https://app.notion.com/p/415f85a5dff881cd9cc6cdc4ac37f918) · Check 3 · Existing status: To do

- **An Sokrachana**: `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`, `jolmerl_backend/tests/test_playlist.cpp`. Implement and test playlist links, ownership, cursor and the operation named in this task.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`. Provide per-user persistence; register the standalone Playlist test target for cleanup/reload tests.

Playlist stores book IDs. Keep file writes in FileManager, with mutations and saves coordinated by the calling route.

Prerequisites: [Agree template variables and form/route contract](https://app.notion.com/p/415f85a5dff88170bc23f0fb892799fa)

## Build history and playlist templates

[Notion task](https://app.notion.com/p/415f85a5dff8816bb59ae867ab074dbd) · Check 3 · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/history.html`, `jolmerl_frontend/templates/playlist.html`, `jolmerl_backend/src/routes/HistoryRoutes.h`, `jolmerl_backend/src/routes/HistoryRoutes.cpp`, `jolmerl_backend/src/routes/PlaylistRoutes.h`, `jolmerl_backend/src/routes/PlaylistRoutes.cpp`, `jolmerl_backend/src/routes/ReaderRoutes.h`, `jolmerl_backend/src/routes/ReaderRoutes.cpp`. Implement history/playlist pages, actions and reading navigation; call An's DLL methods and Meas's persistence APIs.

Prerequisites: [Implement History::remove()](https://app.notion.com/p/415f85a5dff8811e8cded534bfca366b); [Implement History::clear()](https://app.notion.com/p/415f85a5dff8814b98b3f3025ccd866c); [Implement Playlist::next() and previous()](https://app.notion.com/p/415f85a5dff881089af9e3284cf0270a); [Implement Playlist::removeBook()](https://app.notion.com/p/415f85a5dff88125819dc22b28ab8cd5); [Implement History::previousBook()](https://app.notion.com/p/415f85a5dff881768e47fd77e51f9ace); [Implement saved-page resume lookup](https://app.notion.com/p/415f85a5dff881a496b4e8b496f99eb4); [Implement History::nextBook()](https://app.notion.com/p/415f85a5dff881a5804dc82a342165b3); [Implement Playlist::addBook()](https://app.notion.com/p/415f85a5dff881cd9cc6cdc4ac37f918); [Build TXT/PDF reader templates and reading routes](https://app.notion.com/p/415f85a5dff8811a8defdfcc6ef57fa2)

## Verify DLL/OOP/CRUD/File I/O end to end

[Notion task](https://app.notion.com/p/415f85a5dff881fdae51f150a064d085) · Check 3 · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/`, `jolmerl_backend/src/routes/`, `jolmerl_frontend/TEMPLATE_VARIABLES.md`. Explain/demonstrate frontend pages, Crow request-to-core flow and template contract.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`, `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/tests/test_library.cpp`. Explain/demonstrate Book, Library DLL and catalog CRUD.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`, `jolmerl_backend/tests/test_history.cpp`, `jolmerl_backend/tests/test_playlist.cpp`. Explain/demonstrate DLL links, back/forward, resume, playlist and cleanup.
- **Meas Sokpisey**: `jolmerl_backend/CMakeLists.txt`, `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/User.cpp`, `jolmerl_backend/src/models/Admin.h`, `jolmerl_backend/src/models/Admin.cpp`, `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/src/utils/StringUtils.h`, `jolmerl_backend/src/utils/Session.h`, `jolmerl_backend/README.md`. Explain/demonstrate OOP, auth, sessions, file persistence and reproducible build.

Run the three standalone DLL tests and full browser journeys; verify independent users, permissions, restart persistence and empty/single/multiple lists. Record evidence in this task. Fix failures in the module owner's listed files.

Prerequisites: [Implement Library cleanup and DLL console tests](https://app.notion.com/p/415f85a5dff88156a94afd2fc3d3b2b3); [Add standalone History DLL console tests](https://app.notion.com/p/415f85a5dff881e481fec7dcd29dcee0); [Test Playlist cleanup and reload](https://app.notion.com/p/415f85a5dff8810387c5f22b44708224); [Connect admin Book CRUD to FileManager](https://app.notion.com/p/415f85a5dff881a291a8d7090a5472cd); [Build TXT/PDF reader templates and reading routes](https://app.notion.com/p/415f85a5dff8811a8defdfcc6ef57fa2); [Build history and playlist templates](https://app.notion.com/p/415f85a5dff8816bb59ae867ab074dbd)

## Implement custom-book extra

[Notion task](https://app.notion.com/p/415f85a5dff8815f9400c9971838def3) · Final · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/custom_book.html`, `jolmerl_backend/src/routes/BookRoutes.h`, `jolmerl_backend/src/routes/BookRoutes.cpp`. Own the extra's form/page and Crow adapter.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`, `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`. Own content/metadata validation and catalog insertion.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/User.cpp`, `jolmerl_backend/data/books/`, `jolmerl_backend/data/books.txt`. Own content persistence and role/permission checks.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`. Verify generated/published books integrate with history/playlist through existing APIs; edit DLL files only if needed.

Extra after core milestones pass. Agree fields and behavior in TEMPLATE_VARIABLES.md before implementing; use the existing Book/catalog/storage structure rather than inventing another module.

Prerequisites: [Verify DLL/OOP/CRUD/File I/O end to end](https://app.notion.com/p/415f85a5dff881fdae51f150a064d085)

## Implement admin stories extra

[Notion task](https://app.notion.com/p/415f85a5dff881d58038efcc496ee13f) · Final · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/admin/stories.html`, `jolmerl_backend/src/routes/AdminRoutes.h`, `jolmerl_backend/src/routes/AdminRoutes.cpp`. Own the extra's form/page and Crow adapter.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`, `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`. Own content/metadata validation and catalog insertion.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/src/models/Admin.h`, `jolmerl_backend/src/models/Admin.cpp`, `jolmerl_backend/data/books/`, `jolmerl_backend/data/books.txt`. Own content persistence and role/permission checks.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`. Verify generated/published books integrate with history/playlist through existing APIs; edit DLL files only if needed.

Extra after core milestones pass. Agree fields and behavior in TEMPLATE_VARIABLES.md before implementing; use the existing Book/catalog/storage structure rather than inventing another module.

Prerequisites: [Verify DLL/OOP/CRUD/File I/O end to end](https://app.notion.com/p/415f85a5dff881fdae51f150a064d085)

## Implement writing and posting a book extra

[Notion task](https://app.notion.com/p/415f85a5dff881d897f8d99bdaab6ed0) · Final · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/write_book.html`, `jolmerl_backend/src/routes/BookRoutes.h`, `jolmerl_backend/src/routes/BookRoutes.cpp`. Own the extra's form/page and Crow adapter.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`, `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`. Own content/metadata validation and catalog insertion.
- **Meas Sokpisey**: `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/User.cpp`, `jolmerl_backend/data/books/`, `jolmerl_backend/data/books.txt`. Own content persistence and role/permission checks.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`. Verify generated/published books integrate with history/playlist through existing APIs; edit DLL files only if needed.

Extra after core milestones pass. Agree fields and behavior in TEMPLATE_VARIABLES.md before implementing; use the existing Book/catalog/storage structure rather than inventing another module.

Prerequisites: [Verify DLL/OOP/CRUD/File I/O end to end](https://app.notion.com/p/415f85a5dff881fdae51f150a064d085)

## Prepare final code, report and sample library

[Notion task](https://app.notion.com/p/415f85a5dff881b8bb35d945bf53194d) · Final · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/`, `jolmerl_backend/src/routes/`, `jolmerl_frontend/TEMPLATE_VARIABLES.md`. Explain/demonstrate frontend pages, Crow request-to-core flow and template contract.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`, `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/tests/test_library.cpp`. Explain/demonstrate Book, Library DLL and catalog CRUD.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`, `jolmerl_backend/tests/test_history.cpp`, `jolmerl_backend/tests/test_playlist.cpp`. Explain/demonstrate DLL links, back/forward, resume, playlist and cleanup.
- **Meas Sokpisey**: `jolmerl_backend/CMakeLists.txt`, `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/User.cpp`, `jolmerl_backend/src/models/Admin.h`, `jolmerl_backend/src/models/Admin.cpp`, `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/src/utils/StringUtils.h`, `jolmerl_backend/src/utils/Session.h`, `jolmerl_backend/README.md`. Explain/demonstrate OOP, auth, sessions, file persistence and reproducible build.
- **Liem Sievthing**: `jolmerl_backend/data/books.txt`, `jolmerl_backend/data/books/`. Prepare permitted sample book metadata/content with Meas's file-format guidance.

Everyone contributes their module's diagrams/results to the final report under doc/. Meas maintains build/run instructions; Rin combines UI evidence. Report filename is to be agreed.

Prerequisites: [Verify DLL/OOP/CRUD/File I/O end to end](https://app.notion.com/p/415f85a5dff881fdae51f150a064d085)

## Prepare presentation slides and full walkthrough

[Notion task](https://app.notion.com/p/415f85a5dff881199580ecf16391b115) · Presentation · Existing status: To do

- **Rin Layheang**: `jolmerl_frontend/templates/`, `jolmerl_backend/src/routes/`, `jolmerl_frontend/TEMPLATE_VARIABLES.md`. Explain/demonstrate frontend pages, Crow request-to-core flow and template contract.
- **Liem Sievthing**: `jolmerl_backend/src/models/Book.h`, `jolmerl_backend/src/models/Book.cpp`, `jolmerl_backend/src/ds/Library.h`, `jolmerl_backend/src/ds/Library.cpp`, `jolmerl_backend/tests/test_library.cpp`. Explain/demonstrate Book, Library DLL and catalog CRUD.
- **An Sokrachana**: `jolmerl_backend/src/ds/History.h`, `jolmerl_backend/src/ds/History.cpp`, `jolmerl_backend/src/ds/Playlist.h`, `jolmerl_backend/src/ds/Playlist.cpp`, `jolmerl_backend/tests/test_history.cpp`, `jolmerl_backend/tests/test_playlist.cpp`. Explain/demonstrate DLL links, back/forward, resume, playlist and cleanup.
- **Meas Sokpisey**: `jolmerl_backend/CMakeLists.txt`, `jolmerl_backend/src/models/User.h`, `jolmerl_backend/src/models/User.cpp`, `jolmerl_backend/src/models/Admin.h`, `jolmerl_backend/src/models/Admin.cpp`, `jolmerl_backend/src/storage/FileManager.h`, `jolmerl_backend/src/storage/FileManager.cpp`, `jolmerl_backend/src/utils/StringUtils.h`, `jolmerl_backend/src/utils/Session.h`, `jolmerl_backend/README.md`. Explain/demonstrate OOP, auth, sessions, file persistence and reproducible build.

Everyone contributes their module's walkthrough/slides under doc/; Rin assembles the deck. Presentation date remains TBD.

Prerequisites: [Verify DLL/OOP/CRUD/File I/O end to end](https://app.notion.com/p/415f85a5dff881fdae51f150a064d085); [Prepare final code, report and sample library](https://app.notion.com/p/415f85a5dff881b8bb35d945bf53194d)


