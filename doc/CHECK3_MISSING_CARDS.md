# Check 3: missing Notion cards

Board: "jolmerl c++". Checkpoint: **Check 3**. Due: 2026-12-04. Priority: Must. Scope: Current. Status: To do.

| # | Card | Area | Who | Files |
|---|---|---|---|---|
| 1 | Merge Playlist and History branch into main (PR 18) | Backend | Sokrachana, Layheang | `ds/Playlist.*`, `ds/History.*`, `CMakeLists.txt` |
| 2 | Save and load playlist files (`playlist/<userId>.txt`) | Backend | Sokpisey | `storage/FileManager.*` |
| 3 | Connect Playlist to TeamApi (add, remove, list, delete-book cleanup) | Backend | Sokpisey, Layheang | `routes/TeamApi.*` |
| 4 | Agree History rule: book read again keeps its place or moves to front; Playlist stop or wrap at the ends | Backend | Everyone | `ds/History.cpp`, `tests/test_history_ops.cpp` |
| 5 | Connect History page routes (list, Remove, Clear) | Crow | Layheang | `routes/HistoryRoutes.cpp`, `templates/history.html` |
| 6 | Connect Playlist page routes (view, add, remove) | Crow | Layheang | `routes/PlaylistRoutes.cpp`, `templates/playlist.html` |
| 7 | Add "Add to playlist" button on book details | Frontend | Layheang | `templates/book_details.html`, `routes/BookRoutes.cpp` |
| 8 | Add Previous book, Next book and Continue reading in the reader | Frontend | Layheang | `routes/ReaderRoutes.cpp`, `templates/reader.html`, `templates/reader_pdf.html` |
| 9 | Test clear, save and restart together for History and Playlist | Testing | Sokrachana | `tests/test_history_ops.cpp`, `tests/test_playlist.cpp`, `tests/test_storage.cpp` |
| 10 | Fix `test_book.cpp`, add website test scripts, add an automatic test run | Testing | Sievthing, Layheang | `tests/test_book.cpp`, `CMakeLists.txt` |
| 11 | Run the Check 3 demo end to end and take screenshots | Testing | Everyone | `doc/assets/demo`, `doc/PRESENTATION_SCRIPT.md` |

Playlist owner: **Sokrachana** (she is still working on it; the 5 Playlist cards in Notion say An Sokrachana again). Her Playlist list code is in PR 18.

Order: 1 → 2 → 3 → 5, 6, 8. Card 4 is needed before 5 and 8. Card 11 is last.
