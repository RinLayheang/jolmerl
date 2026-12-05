# Check 1 status: all 24 cards

30 November 2026. Code is on Layheang's computer, branch `layheang/check2-reader-admin`, **not committed or pushed**. Much of it was written with AI help: **each owner should read their part, test it and be able to explain it.** Notion statuses were not changed.

**Mark:** ✅ code written and tested on this computer · 🟡 done in part, see note

## Check 1 demo

> "Log in as user and admin; the account survives a restart."

✅ Works in tests: a new user and the admin log in again after the server restarts. Books, book files and reading positions also remain.

## Liem (6)

| Card | State | Note |
|---|---|---|
| Book constructors and accessors | ✅ | Liem's own code, including the checks |
| `addBook` | ✅ | Added `size++` |
| `findBook` | ✅ | Liem's code |
| `updateBook` | ✅ | Liem's code |
| `deleteBook` | ✅ | **Rewritten**: search first, then reconnect and delete |
| Cleanup and console tests | ✅ | Liem blocked copying; `tests/test_library.cpp` added |

Also added: `getAllBooks()` and `getSize()`.

## An (2)

| Card | State | Note |
|---|---|---|
| History node ownership and insertion | ✅ | `addOrUpdate` now checks the last node; copying blocked |
| History console tests | ✅ | `tests/test_history.cpp` |

Also added because the website needs them (Check 2 cards): `updatePage`, a fixed `removeBook`, `getSavedPage`, `clear`, with `tests/test_history_ops.cpp`. A book read again **keeps its place** in the list; the team still has to agree this rule.

## Sokpisey (10)

| Card | State | Note |
|---|---|---|
| Repair assembler, clean build | 🟡 | Builds here. **Sokpisey must build on their own computer** |
| User and Admin inheritance | ✅ | |
| TXT parsing and escaping | ✅ | |
| FileManager user load/save | ✅ | Connected |
| Account registration | ✅ | Connected. The form's `name` is not saved |
| Login verification | ✅ | Connected. Windows only |
| Sessions and logout | ✅ | Connected. No expiry |
| Admin permission checks | ✅ | |
| FileManager catalog load/save | ✅ | Connected to `Library` |
| History and playlist load/save | 🟡 | History connected. Playlist file functions tested, but `Playlist` is Check 3 |

Details: `SOKPISEY_CHECK1_NOTES.md` (its "not connected" notes about books and history are now out of date).

## Layheang (5)

| Card | State | Note |
|---|---|---|
| Template and route contract | 🟡 | Written; **teammates must confirm** it and answer the open questions |
| Connect Crow | ✅ | Loads data at startup; all route files registered |
| Shared layout and admin dashboard | ✅ | Real accounts and books |
| Home and book detail | 🟡 | Real books. **Add to playlist** says "Coming soon" until `Playlist` (Check 3) |
| Login and registration | ✅ | Real accounts |

## Everyone (1)

Project structure: Completed before.

## Tests run here

| Test | Result |
|---|---|
| Fresh code build | no warnings |
| `ctest`: storage, library, history, history operations | 4 of 4 pass |
| Website: Check 1 flows | 49 pass |
| Website: Check 2 flows | 79 pass |
| Whole system across restarts | 23 pass |
| Python demo | 54 pass |

The website test scripts are not in the repository. The tests used temporary data folders.

## Before saying "completed"

1. Each owner builds and runs `ctest` on their own computer.
2. Each owner reads their code and explains it to the team.
3. The team confirms the route contract.
4. Someone opens the site in a normal browser and tries the demo, **including a restart**. Also open a PDF: it was not confirmed on screen.
5. Commit, pull request, review, merge. Then update the Notion cards.

## Before committing

Running the server writes `data/users.txt` (password hashes) and `data/books.txt`. Git tracks both. Stop tracking them, which keeps your local files:

```powershell
git rm --cached jolmerl_backend/data/users.txt jolmerl_backend/data/books.txt
```

The new `.gitignore` lines then keep them out of Git. Tell teammates: when they pull this change, Git removes their copies of these two files, so back up anything in them first.
