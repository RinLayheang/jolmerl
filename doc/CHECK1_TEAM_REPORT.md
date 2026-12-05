# JolMerl: Check 1 progress report

**Date:** 1 December 2026 · **Code:** GitHub `main` at `4a5312c` · **Proposal date for Check 1:** 20 November

## Proposal plan

| Tasks done (planned) | Demo (planned) |
|---|---|
| Server, file save/load, login; Book and Library classes; History DLL tests; login, dashboard and book list pages | Log in as user and admin; account survives a restart |

## Tasks

✅ code passed our tests · 🟡 works partly. A ✅ does not mean the Notion card is Completed.

| Planned item | Owner | Status | What we can show |
|---|---|---|---|
| Server | Layheang, Sokpisey | ✅ | Crow server builds and runs; pages and styles load |
| File save/load | Sokpisey | ✅ | Users and books are saved to text files and loaded again |
| Login | Sokpisey, Layheang | ✅ | Register, log in, log out; password hashes are saved, not passwords |
| Book and Library classes | Liem | ✅ | Books are kept in our doubly linked list: add, find, update, delete |
| History DLL tests | An | ✅ | Console tests for empty, one and many records, both link directions and cleanup |
| Login page | Layheang | ✅ | Login and register pages with error messages |
| Dashboard page | Layheang | ✅ | Admin sees the catalog; a normal user is refused |
| Book list page | Layheang | ✅ | Book list, search, category filter and details |

## Demo: log in as user and admin; account survives a restart

**Result: ✅ passed in our automated tests.**

| Step | Expected |
|---|---|
| 1. Register a new user with a made-up password | Signed in |
| 2. Stop the server (Ctrl+C) and start it again | The server loads the saved files |
| 3. Log in as the new user | Works |
| 4. Open the admin page as this user | Refused |
| 5. Log in as admin (demo sign-in on the login page) | Dashboard opens |

## Tests run on 1 December

| Test | Result |
|---|---|
| Fresh build | No warnings |
| Console tests: files and accounts, Library, History, History operations | 4 of 4 passed |
| Check 1 website checks | 49 of 49 passed |
| Restart checks (accounts, books, files, reading positions) | 23 of 23 passed |

Tests ran on one computer with temporary data. The website test scripts are not in the repository.

## Still open

| Open item | Who |
|---|---|
| Confirm the route and function-name list | Everyone |
| Build and test on own computer (account code is Windows only) | Sokpisey |
| Do not merge `admin_pisey` yet: it conflicts with `main` and does not compile | Sokpisey |
| "Add to playlist" and playlist saving need `Playlist` (Check 3) | An, Sokpisey, Layheang |
| Each member reads, tests and explains their own part | Everyone |
| Update Notion after review: today 1 of 24 Check 1 cards is Completed and 23 are To do | Everyone |
