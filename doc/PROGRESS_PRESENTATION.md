# JolMerl progress update

**Rin Layheang · November 20, 2026**

## Opening

“My part of JolMerl is the frontend and the C++ routes that connect it to the team’s modules. The frontend is ready to demonstrate with mock data. Crow now runs the catalog and book-details flow using the same templates.”

## What I completed

- Built the catalog, book details, sign-in and registration, TXT and PDF readers, playlists, reading history, writing and import screens, and admin book management.
- Applied the cobalt design and adapted the layout for phones, tablets, desktops, and browsers that expose a dual-screen hinge. Checked 13 screens at six viewport sizes and tested hinge placement with Chrome emulation.
- Set up a Python demo with 14 sample books and separate reader and admin accounts. It demonstrates saving reading progress, managing a playlist, publishing a draft, and editing the catalog.
- Configured the C++ server with Crow and Asio. It renders Discover and book details with three fixtures, supports title and author search and category filters, and returns a styled HTTP 404 for missing books.

## Three-minute demo

1. **Crow catalog.** Open [port 8080](http://127.0.0.1:8080/). Search for **Mara Reyes** and open **The Last Lighthouse**. Show the shared book detail page.
2. **Reader workflow.** Open the [Python demo on port 8765](http://127.0.0.1:8765/). Sign in as `reader` with password `jolmerl-demo`. Open **Reading History** and resume **The Last Lighthouse**. In a freshly started demo, it resumes at page 2.
3. **Admin workflow.** Sign out and sign in as `admin` with the same demo password. Show the catalog table and open **Add book**.

Use the [README](../README.md) to start both servers before presenting.

## What comes next

“Next I’ll replace the Crow catalog fixtures with Liem’s Library lookup, then connect An’s History and Playlist modules and Meas’s account, session, and storage APIs. Once those routes are connected, we can test permissions and verify that reading progress survives a server restart.”

The Python demo resets on restart. Its account and persistence behavior is simulated. The [frontend contract](../jolmerl_frontend/TEMPLATE_VARIABLES.md) defines the route and template fields for integration.
