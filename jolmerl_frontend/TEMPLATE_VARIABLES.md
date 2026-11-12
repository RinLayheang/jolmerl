# Template variables — draft backend contract

Templates use Crow Mustache. Configure its template root to the absolute path of `../jolmerl_frontend/templates` relative to the backend project. Partial names include their path and extension: `{{>partials/header.html}}` and `{{>partials/footer.html}}`.

Serve only `static/` at `/static/`. E-book files are delivered through authenticated reader routes, never public static paths. These are proposed variable names for the team to implement, not existing backend functionality.

Common context: `is_admin` (boolean). Use escaped `{{name}}` for untrusted text. Lists use Mustache sections and per-item fields; define final item fields with the backend before implementing screens.

| Template | Context variables |
| --- | --- |
| `login.html` | username, error |
| `register.html` | name, username, error |
| `home.html` | query, books |
| `book.html` | book, in_playlist, message |
| `reader.html` | book, content, page, total_pages, prev_page_url, next_page_url, prev_book_url, next_book_url |
| `reader_pdf.html` | book, pdf_url, page |
| `history.html` | history, message |
| `playlist.html` | playlist, message |
| `custom_book.html` | message |
| `write_book.html` | story, error |
| `admin/dashboard.html` | stats |
| `admin/book_form.html` | book, error, form_action |
| `admin/stories.html` | stories, message |

`book`: proposed id, title, author, category, year, file_type, cover_url. `books`, `history`, `playlist`, and `stories` are lists; list-item shapes remain to be agreed. `stats` is a proposed dashboard object. Page numbers are one-based. All URLs are server-generated and validated.

Forms, action methods, validation, CSRF handling, sessions, and the story/custom-book workflow still need implementation and agreement. The scaffold does not remove or implement borrowing features; confirm how the earlier loan requirements fit the updated scope before adding routes.
