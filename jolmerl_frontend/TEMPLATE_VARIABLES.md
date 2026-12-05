# JolMerl frontend contract

The production screens are in `templates/` and use Crow Mustache. Point Crow's template root to that directory and serve `static/` at `/static/`. Partial names include the path and extension, for example `{{>partials/header.html}}`. Render template values with escaped Mustache tags.

The Python mock server and Crow use these same templates. Crow currently implements the Check 1 pages (Discover, book details, register, login, logout, admin dashboard) and the Check 2 pages (TXT/PDF reader; admin add, edit and delete). Books, book files, accounts and reading positions are saved in `jolmerl_backend/data/` through the team's code (see "Team function names"). The History page (list, Remove, Clear) and the reader's Previous/Next book (with `source=history`) work in Crow. The Playlist page and the Add to playlist button work in Crow too (`source=playlist` gives Previous/Next book). Writing, import and stories require sign-in and show "Coming soon" (HTTP 501). The rows below are the shared contract for backend integration. Keep identity, permissions, and book files in the server layer. Only public frontend assets belong in `static/`.

## Shared view model

Every rendered page expects `navigation` (array of `label`, `url`, `icon`, and `active`), `user` (truthy when signed in), and `csrf_token`. Use icon keys `discover`, `playlist`, `history`, `write`, and `admin`. Show the admin item only to admins and enforce the role in the route handlers. Include `message` or `error` as plain text when applicable. Set `is_demo` only in the local preview.

Crow no longer sets `catalog_preview`; account and book actions are shown.

A book row contains `id`, `title`, `author`, `category`, `year`, `file_type`, `description`, optional `cover_url`, `detail_url`, and `read_url`. Include `saved_page` when there is a resume point, `total_pages` for the history list, and `in_playlist` for book details. Validate asset URLs and generate links server-side. Page numbers start at 1.

## Page routes

| GET route | Template | Additional view model |
| --- | --- | --- |
| `/` | `home.html` | `query`, `shelf_title`, `categories` (items with `name` and `selected`), `books`, `more_books`, `has_more`. Query parameters are `q` and `category`. |
| `/book/:id` | `book.html` | `book` |
| `/reader/:id` | `reader.html` or `reader_pdf.html` | `book`, `content` (TXT) or `pdf_url` (PDF), `page`, `total_pages`, optional `prev_page_url`, `next_page_url`, `prev_book_url`, `next_book_url`, and `has_book_navigation`. Optional query parameters are `page` and `source` (`playlist` or `history`). |
| `/reader/:id/pdf` | PDF response | Authenticated file delivery as `application/pdf`. |
| `/playlist` | `playlist.html` | `playlist` (ordered book rows with reader links carrying `source=playlist`) |
| `/history` | `history.html` | `history` (book rows with reader links carrying `source=history`), `has_history` |
| `/login` | `login.html` | `username` when redisplaying input |
| `/register` | `register.html` | `name`, `username` when redisplaying input |
| `/write-book` | `write_book.html` | `story` with `title`, `category`, and `content`. Supply an empty story context for a new draft. |
| `/custom-book` | `custom_book.html` | `title`, `author`, `category` when redisplaying input |
| `/admin` | `admin/dashboard.html` | `books` |
| `/admin/books/new`, `/admin/books/:id/edit` | `admin/book_form.html` | `book` (empty fields for create), `heading`, `form_action`, `file_label`, `require_file` |
| `/admin/stories` | `admin/stories.html` | `stories` (book rows) |
| Error response | `error.html` | `heading`, `detail` |

## Form routes

All POST forms send `csrf_token`. On successful writes, redirect with HTTP 303. On validation failure, render the form with the submitted non-secret values and an error message. Authenticate reader, playlist, history, writing, and import operations. Require an admin session for all admin pages and actions.

| POST route | Form fields |
| --- | --- |
| `/login` | `username`, `password` |
| `/register` | `name`, `username`, `password` |
| `/logout` | CSRF token only |
| `/playlist/add`, `/playlist/remove`, `/history/remove` | `book_id` |
| `/history/clear` | CSRF token only |
| `/write-book` | `title`, `category`, `content`, `intent` (`draft` or `publish`) |
| `/custom-book` | Multipart `title`, `author`, `category`, `file` (TXT/PDF) |
| `/admin/books/new`, `/admin/books/:id/edit` | Multipart `title`, `author`, `category`, `year`, `description`, `file` (optional on edit) |
| `/admin/books/:id/delete` | CSRF token only |

Save the requested page when rendering the reader. The PDF screen updates progress through JolMerl's Previous/Next controls. A native PDF viewer does not expose its internal scroll position to the app.

## Profile, views and writing

Crow now implements the **writing** routes below (`/write-book`, `/write-book/new`, `/write-book/:draft_id`, `/write-book/autosave`, `/write-book/:draft_id/delete`). Every signed-in user, admin or not, can write and publish a book. A draft is saved in `data/drafts/<userId>_<draftId>.txt`; publishing makes a normal TXT book posted by the writer (limit 100,000 bytes, a Khmer letter uses 3 bytes). `views_label` on the hub shows the book category. Crow does not implement the **profile** routes or the view count yet, so those stay in the Python demo. Each POST form sends `csrf_token`.

| Route | Template or result | Data or form fields |
| --- | --- | --- |
| GET `/profile` | `profile.html` | `profile` (`name`, `username`, `role`, `initial`, `reading_count`, `playlist_count`, `draft_count`, `book_count`), `my_books` |
| POST `/profile` | redirect | `name` |
| POST `/profile/password` | redirect | `current_password`, `new_password`, `confirm_password` |
| GET `/book/:id` | `book.html` | `book.views_label`; one view per book in a browser session |
| GET `/write-book` | `write_hub.html` (replaces the editor at this address) | `drafts` (`id`, `title`, `words`, `updated`), `has_drafts`, `my_books`, `has_books` |
| GET `/write-book/new`, `/write-book/:draft_id` | `write_book.html` | `story` (`draft_id`, `title`, `category`, `content`) |
| POST `/write-book` | redirect | `draft_id` (empty for new), `title`, `category`, `content`, `intent`. A draft needs a title or text; publishing needs all three |
| POST `/write-book/autosave` | JSON `draft_id`, `saved_at`, or `error` | the same fields |
| POST `/write-book/:draft_id/delete` | redirect | CSRF token only |
| `/custom-book` | `custom_book.html` | as below, plus optional `description` |

Only the draft's owner may open, change or delete it. The reader shows each text page on an A4-shaped sheet.

## Team function names

Layheang reported that the team will follow these names. All are in `namespace jolmerl`. The routes call them through `jolmerl_backend/src/routes/TeamApi.h`; `TeamApi.cpp` connects them to the core classes.

| Owner | Function | Result |
| --- | --- | --- |
| Liem | `bool Library::addBook(const Book& book)` | in the code; used from Check 2 |
| Liem | `const Book* Library::findBook(int id) const` | `nullptr` if not found |
| Liem | `bool Library::updateBook(...)` | in the code; used from Check 2 |
| Liem | `void Library::deleteBook(int id)` | in the code; used from Check 2 |
| Liem | `vector<Book> Library::getAllBooks() const` | **new**; oldest book first |
| Liem | `Book` getters: `getID`, `getTitle`, `getAuthor`, `getCategory`, `getFiletype`, `getYear`, `getDescrip` | keep these names |
| Meas | `bool loadBooks(const string& path, Library& library)` | load at startup |
| Meas | `bool registerUser(const string& username, const string& password, string& error)` | `false` and a message on failure; the username arrives in lowercase |
| Meas | `const User* verifyLogin(const string& username, const string& password)` | `nullptr` = failed |
| Meas | `const User* findUserById(int id)` | `nullptr` if not found; the pointer must stay valid |
| Meas | `string createSession(int userId)` | long random token |
| Meas | `int findUserId(const string& token)` | `-1` = not signed in |
| Meas | `void destroySession(const string& token)` | logout |

An: no function is needed for these Check 1 pages.

### Connected

All the Check 1 functions are connected. Books use `ds/Library` with `storage/FileManager`; accounts use `storage/AccountStore`; sessions use `utils/Session.h`. Call `startData` once at startup.

### Cookies and CSRF

| Cookie | Use |
| --- | --- |
| `jm_session` | session token; replaced at login and removed at logout |
| `jm_csrf` | random token that each POST form must send as `csrf_token`, also before login |
| `jm_next` | local path to return to after sign-in |

All are `HttpOnly`, `SameSite=Lax` and `Path=/`. Add `Secure` if the site uses HTTPS.

### Still open

- Meas: the register form sends `name`, but `User` has no name. Crow checks it and does not save it.
- Meas: review the CSRF and cookie method above.

## Check 2 function names (suggested, not yet agreed)

These come from the Check 2 guide. The routes call them through `TeamApi.h`; `TeamApi.cpp` implements them with `Library`, `History` and `FileManager`.

| Owner | Function in `TeamApi.h` | Note |
| --- | --- | --- |
| Liem | `nextBookId`, `addBook`, `updateBook`, `deleteBook` | forward to `Library`; an ID is never used twice |
| Liem | `checkUpload(fileName, content, error)` | `"txt"`, `"pdf"` or `""` |
| Liem | `splitPages(text, pageSize = 1600)` | TXT pages; a form feed starts a new page |
| Meas | `saveBooks`, `saveBookFile`, `readBookFile`, `removeBookFile` | `false` on failure; the file name comes from the ID |
| An, Meas | `addToHistory`, `getSavedPage` (0 = none), `removeFromAllHistories`, `saveHistory` | one position per user and book |

Behaviour to agree:

- The admin form has an extra field, `pages`, required for a new PDF, because C++ does not count PDF pages yet. Crow shows it with `ask_pdf_pages`; the Python demo does not.
- Uploads are limited to 5 MB; a much larger request gets 413.
- If saving fails, the earlier steps are undone.
- Deleting a book removes its file and every saved position. Playlists come in Check 3.
- Reader: `?page=` first, then the saved page, then 1, kept within the book. The PDF page number follows the Previous/Next buttons only.
- Previous and next **book** from `source` come in Check 3.

## Team integration decisions

| Owner | Confirm before wiring their routes |
| --- | --- |
| Layheang | Keep the paths and methods in this document as the HTTP interface. Map core results to view models and form errors. Verify each route against the shared templates. |
| Liem | Confirm the `Book`/Library API for title and author search, category filters, catalog order, stable book IDs, and metadata returned for details. |
| An | Confirm History and Playlist APIs for saved pages, ordered traversal, removal, and clearing. Agree how the reader chooses the previous and next book for each `source`. |
| Meas | Confirm user verification, session issue/lookup/revocation, the session cookie policy, CSRF token lifecycle, and FileManager APIs for authenticated TXT/PDF access and persistence failures. |

The mock server is the reference for visible form behavior. For the Crow implementation, use an opaque browser session, return HTTP 403 on authenticated role denial, and return HTTP 404 for a missing book. Confirm production cookie settings and the internal error mapping with the respective module owners.
