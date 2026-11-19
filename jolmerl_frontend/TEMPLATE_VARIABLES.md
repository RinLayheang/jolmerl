# JolMerl frontend contract

The production screens are in `templates/` and use Crow Mustache. Point Crow's template root to that directory and serve `static/` at `/static/`. Partial names include the path and extension, for example `{{>partials/header.html}}`. Render template values with escaped Mustache tags.

The Python mock server and Crow use these same templates. Crow currently implements Discover and book details with fixture books. The remaining rows below are the proposed shared contract for backend integration. Keep identity, permissions, and book files in the server layer. Only public frontend assets belong in `static/`.

## Shared view model

Every rendered page expects `navigation` (array of `label`, `url`, `icon`, and `active`), `user` (truthy when signed in), and `csrf_token`. Use icon keys `discover`, `playlist`, `history`, `write`, and `admin`. Show the admin item only to admins and enforce the role in the route handlers. Include `message` or `error` as plain text when applicable. Set `is_demo` only in the local preview.

The fixture-backed Crow preview sets `catalog_preview` to hide account and book actions while their Crow routes are pending. Leave this flag unset when those actions are available.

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

## Team integration decisions

| Owner | Confirm before wiring their routes |
| --- | --- |
| Layheang | Keep the paths and methods in this document as the HTTP interface. Map core results to view models and form errors. Verify each route against the shared templates. |
| Liem | Confirm the `Book`/Library API for title and author search, category filters, catalog order, stable book IDs, and metadata returned for details. |
| An | Confirm History and Playlist APIs for saved pages, ordered traversal, removal, and clearing. Agree how the reader chooses the previous and next book for each `source`. |
| Meas | Confirm user verification, session issue/lookup/revocation, the session cookie policy, CSRF token lifecycle, and FileManager APIs for authenticated TXT/PDF access and persistence failures. |

The mock server is the reference for visible form behavior. For the Crow implementation, use an opaque browser session, return HTTP 403 on authenticated role denial, and return HTTP 404 for a missing book. Confirm production cookie settings and the internal error mapping with the respective module owners.
