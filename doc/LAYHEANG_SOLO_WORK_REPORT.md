# Layheang’s JolMerl solo work report

18 November 2026

## Completed tasks

| Task | Result | Verification |
| --- | --- | --- |
| Complete the Crow catalog walkthrough | `GET /book/:id` renders the shared book details template with title, author, category, format, description, and cover. Discover and details use the same three fixtures and view-model mapping. | Built with CMake and Ninja on Windows. All three catalog links returned HTTP 200 and showed the expected author and format. A search result also opened the correct book. |
| Handle unavailable books and actions | An unknown book renders the shared error page with HTTP 404 and a link back to Discover. The Crow preview hides account, reading, and playlist actions while those routes are pending. | Opened `/book/missing`, checked the status and recovery link, and verified the book page fit a 320 px viewport. |
| Review user and admin flows at the integration boundary | Crow covers Discover through details. The Python demo covers account entry, reading and resume, playlists, writing, and admin. The shared templates choose which actions to show from the view model. | Confirmed the Python detail page still shows Read and Add to playlist. Signing in from Read returned to the requested book and resumed page 2. |
| Update setup and handoff documentation | The root README, backend README, and frontend contract describe both previews, the book route, the 404, and the preview-only view flag. | Reviewed the documented paths and ran the Git whitespace check. |
| Prepare a solo walkthrough | The sequence below demonstrates which screens run through Crow and where mock data supports the remaining flows. | The Crow and reader steps were exercised in Chrome. |

## Walkthrough

1. Open [Crow Discover](http://127.0.0.1:8080/), search for **Mara Reyes**, and open **The Last Lighthouse**.
2. Open [a missing book](http://127.0.0.1:8080/book/missing) and use **Back to Discover**.
3. Open [the Python demo](http://127.0.0.1:8765/), sign in as `reader` with `jolmerl-demo`, and resume **The Last Lighthouse** from **Reading History**.
4. Sign in as `admin` with the same demo password to show the catalog manager and book form.

## Team dependencies

| Owner | Needed for the next integration |
| --- | --- |
| Liem | Library lookup, search, category filtering, and book metadata to replace the Crow fixtures. |
| An | History and playlist traversal, saved pages, and per-user mutations. |
| Meas | Account verification, sessions and roles, book file access, and persistence. |
| Layheang and the team | Confirm the [frontend contract](../jolmerl_frontend/TEMPLATE_VARIABLES.md), connect the remaining routes, and verify permissions and persistence end to end. Assemble the final team presentation once the integrated results are available. |

Use the [setup guide](../README.md) to rebuild or restart either preview.
