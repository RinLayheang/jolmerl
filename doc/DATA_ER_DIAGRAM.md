# JolMerl data ER diagram

Based on the project proposal and the current `Book` and `User` classes. JolMerl saves data in text files, not in a database.

![JolMerl data ER diagram](assets/jolmerl-er-diagram.png)

For slides, use the [PNG](assets/jolmerl-er-diagram.png) or the [SVG](assets/jolmerl-er-diagram.svg) (stays sharp at any size).

<details>
<summary>Text version (Mermaid)</summary>

```mermaid
erDiagram
    USER ||--o{ HISTORY_ENTRY : "has"
    USER ||--o{ PLAYLIST_ENTRY : "saves"
    BOOK ||--o{ HISTORY_ENTRY : "appears in"
    BOOK ||--o{ PLAYLIST_ENTRY : "appears in"
    USER |o--o{ BOOK : "posts"

    USER {
        int id PK
        string username UK
        string passwordHash
        string role "user or admin"
    }
    BOOK {
        int id PK
        string title
        string author
        string category
        string filePath
        string fileType "txt or pdf"
        int totalPages
        int postedBy FK "user id, 0 = built-in"
        int year "0 = unknown"
        string description "may be empty"
    }
    HISTORY_ENTRY {
        int userId PK, FK "from the file name"
        int bookId PK, FK
        int lastPage "1 or more"
    }
    PLAYLIST_ENTRY {
        int userId PK, FK "from the file name"
        int bookId PK, FK
    }
```

</details>

## Relationships

| Relationship | Meaning |
|---|---|
| User to History entry | One user has zero or many history entries |
| User to Playlist entry | One user saves zero or many playlist entries |
| Book to History entry and Playlist entry | One book can appear in many users' lists |
| User to Book | One user posts zero or many books; a built-in book has no user (`postedBy` = 0) |

A user and a book therefore have two many-to-many links: reading history and playlist.

## Where the data is saved

| Data | File | In memory |
|---|---|---|
| Users | `data/users.txt` | `User`, `Admin` |
| Books | `data/books.txt` | `Library` (doubly linked list) of `Book` |
| History | `data/history/<userId>.txt` | `History` (doubly linked list) |
| Playlist | `data/playlist/<userId>.txt` | `Playlist` (doubly linked list) |
| Book content | `data/books/` (`.txt`, `.pdf`) | Read when needed |

The order of lines in the history and playlist files is the order of the linked list.

## Rules

- `Admin` is not a separate record. It is a user with the admin role (`class Admin : public User`).
- A book appears at most once in a user's history and once in their playlist.
- Deleting a book also removes it from every history and playlist.
- Save a password hash, never the password. The proposal calls this field `password`.
- `year` and `description` are not in the proposal. The frontend uses them.
- Login sessions are not saved data, so they are not in the diagram.

Still to decide as a team: the exact line format of each file.
