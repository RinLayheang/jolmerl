# JolMerl whole website workflow

This follows the Python demo (`jolmerl_frontend/mockups/demo_server.py`), which is the reference for how the C++ site should behave. The C++ Crow server currently has only Discover (`/`) and book details (`/book/:id`).

## 1. All pages

```mermaid
flowchart TD
    Start([Open website]) --> Home["Discover /<br>search and category filter"]
    Home --> Book["Book details /book/:id"]

    Book -->|Read| Auth{Signed in?}
    Home -->|Playlist, History, Write| Auth
    Auth -->|No| Login["Login /login"]
    Login <--> Register["Register /register"]
    Login -->|Success| Back["Return to the requested page<br>otherwise admin to /admin, user to /"]
    Register -->|Success| Back
    Back --> Auth

    Auth -->|Yes| Reader["Reader /reader/:id<br>TXT or PDF"]
    Auth -->|Yes| Playlist["Playlist /playlist"]
    Auth -->|Yes| History["Reading History /history"]
    Auth -->|Yes| Write["Write a Book /write-book"]
    Auth -->|Yes| Custom["Custom book /custom-book"]

    Playlist --> Reader
    History --> Reader
    Write -->|Publish| Book
    Custom -->|Import| Book
```

Discover and book details are open to everyone. If a visitor presses "Add to playlist", the site asks them to sign in and then returns to that book.

## 2. Reading

```mermaid
flowchart TD
    Open["Open /reader/:id"] --> Page{"Page given in the link?"}
    Page -->|Yes| Show["Show that page, kept within 1 and last page"]
    Page -->|No| Saved["Use the saved page, or page 1"]
    Saved --> Show
    Show --> Save["Save page and move book to newest in history"]
    Save --> Turn["Previous / next page"]
    Turn --> Open
    Save --> Move["Previous / next book<br>only when opened from Playlist or History"]
    Move --> Open
```

## 3. Playlist and history

```mermaid
flowchart LR
    B["Book details"] -->|Add to playlist| P["Playlist"]
    P -->|Remove| P
    P -->|Read| R["Reader"]
    R -->|Saved automatically| H["Reading History"]
    H -->|Delete one| H
    H -->|Clear all| H
    H -->|Resume| R
```

## 4. Write or import a book

```mermaid
flowchart TD
    W["Write a Book<br>title, category, text"] --> I{Button}
    I -->|Save draft| D["Draft saved, stay on the page"]
    I -->|Publish| C["Added to the catalog as a story"]
    U["Custom book<br>upload TXT or PDF"] --> C2["Added to the catalog"]
    C --> B["Book details"]
    C2 --> B
```

In the demo, published and imported books appear in the catalog that everyone sees.

## 5. Admin

```mermaid
flowchart TD
    A["Open /admin"] --> L{Signed in?}
    L -->|No| Login["Login"] --> A
    L -->|Yes| R{Admin?}
    R -->|No| F["403 error page"]
    R -->|Yes| D["Dashboard: all books"]
    D --> New["Add book<br>/admin/books/new"]
    D --> Edit["Edit book<br>/admin/books/:id/edit"]
    D --> Del["Delete book"]
    D --> S["Stories<br>/admin/stories"]
    New --> D
    Edit --> D
    Del -->|Also removed from every playlist and history| D
```

## 6. Rules for every page

| Case | Result |
|---|---|
| Form sent without a valid CSRF token | 400 error page |
| Normal user opens an admin page | 403 error page |
| Book or page address does not exist | 404 error page |
| Upload larger than 5 MB | 413 error page |
| Invalid form input | Same form again with an error message |
| Successful form | Redirect (303) to the next page |
| Log out | Session cleared, return to Discover |

The demo keeps data in memory and resets on restart. The C++ version must save it to files.
