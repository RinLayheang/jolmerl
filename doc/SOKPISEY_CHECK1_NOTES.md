# Sokpisey: your Check 1 code, explained

Written on 30 November 2026 with AI help (prepared on Layheang's computer). **Please read it, change what you want, and make sure you can explain it.** Follow your class rules about AI help. Do not mark a card Completed until you agree its criteria are met.

## 1. Your 10 cards

| Card | What the code does | Files | Left to do |
|---|---|---|---|
| Repair assembler, clean build | A clean build and the console test work on Layheang's computer; commands are in the backend README | `CMakeLists.txt`, `README.md` | **Run them on your computer.** A broken `as.exe` on your computer is not fixed by this code |
| User and Admin inheritance | Private data; `Admin : public User`; `isAdmin()` is `virtual` | `models/User.*`, `Admin.*` | Admin book operations are Check 2 |
| TXT parsing and escaping | Safe fields with `\|`, new lines and empty values | `utils/StringUtils.h` | - |
| FileManager user load/save | `users.txt`; damaged file is refused and kept | `storage/FileManager.*` | - |
| Account registration | Checks input, refuses duplicates, hashes, saves | `storage/AccountStore.*` | The form's `name` is not saved |
| Login verification | Checks the password against the hash | `AccountStore`, `utils/PasswordHash.*` | No limit on wrong attempts |
| Sessions and logout | A random token for each browser | `utils/Session.h` | Sessions do not expire; a restart ends them |
| Admin permission checks | `adminPermission(user)` returns a clear answer | `models/Admin.*` | The routes check the role with `isAdmin()` |
| FileManager catalog load/save | Loads and saves `books.txt`; loads into Liem's `Library` | `FileManager.*` | Website still uses sample books. Saving from `Library` needs `getAllBooks()` |
| History and playlist load/save | Saves order and pages for each user | `FileManager.*` | Not connected to An's `History`; `Playlist` is not written |

`password()` is now `passwordHash()`, and the `User()` empty constructor was removed.

## 2. How it works

### Register

```text
route → registerUser → AccountStore
   check username (3-24: a-z, 0-9, _) and password (8-128)
   hashPassword: new random salt + 600000 rounds
   lock → username free? → new ID → add to list
   saveUsers → if saving fails, remove the account again
```

### Log in

```text
verifyLogin → find by username → verifyPassword
   hash the typed password with the SAVED salt and rounds
   same as the saved hash? → the user, else nullptr
then createSession(user id) → the browser keeps the token in a cookie
```

### After a restart

`main` calls `startAccounts` → `loadUsers` reads `users.txt` → accounts are back. Sessions are gone, so users sign in again.

## 3. Words to know

| Word | Simple meaning |
|---|---|
| Hash | A one-way result made from the password. You cannot turn it back |
| Salt | Random bytes added to each password, so equal passwords look different |
| Rounds | The work is repeated many times, so guessing is slow |
| PBKDF2 | The method used here, from the library built into Windows (`bcrypt`). We did **not** invent our own hashing |
| `virtual` / `override` | A `User*` that points to an `Admin` calls the `Admin` function |
| `unique_ptr` | A pointer that deletes its object automatically |
| `mutex` / `lock_guard` | Only one thread changes the data at a time |
| Session token | A long random text. The server remembers which user it belongs to |

## 4. Teacher questions

| Question | Answer |
|---|---|
| Where is the password saved? | It is not. `users.txt` has the hash and salt |
| Why a salt? | Two users with the same password get different hashes |
| Why not `std::hash`? | It is not made for passwords |
| Where is inheritance? | `class Admin : public User` |
| Where is encapsulation? | `User` data is private and read through functions |
| Why keep users as `unique_ptr<User>`? | So an admin stays an `Admin` object, and pointers stay valid |
| What if `users.txt` is damaged? | The server does not start, and the file is not overwritten |
| What if saving fails? | The new account is removed and an error is shown |
| Why write a `.tmp` file first? | A failed write does not destroy the old file |

## 5. Run and test it yourself

From the `jolmerl` folder:

```powershell
cmake -S jolmerl_backend -B jolmerl_backend/build
```

```powershell
cmake --build jolmerl_backend/build
```

```powershell
ctest --test-dir jolmerl_backend/build --output-on-failure
```

```powershell
.\jolmerl_backend\build\jolmerl_backend.exe
```

Then, in the browser: register with a **made-up** password → stop the server with Ctrl+C → start it again → log in. Open `jolmerl_backend/data/users.txt`: you should see hashes only.

**Do not commit `users.txt`** after this test. Git already tracks that file, so check `git status` before every commit.

## 6. Practise

1. In `tests/test_storage.cpp`, find the restart test. Explain why it makes a second `AccountStore`.
2. Add one test: a username with 2 letters is refused.
3. Explain `escapeField("a|b")`. What is saved?
4. What happens if `verifyPassword` gets a damaged hash?
