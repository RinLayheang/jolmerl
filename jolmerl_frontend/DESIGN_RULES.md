# JolMerl design rules

Use a compact, cover-first catalog and a white icon sidebar. The catalog screenshot guides book density and typography. The BookBase screenshot guides sidebar grouping and the cobalt active state. Use JolMerl's own wordmark, icons, and navigation labels.

## Color

| Role | Hex |
| --- | --- |
| Catalog background | `#F8F9FB` |
| Sidebar and panels | `#FFFFFF` |
| Titles, headings, and active navigation text | `#111827` |
| Author names and inactive navigation text | `#566171` |
| Dividers and inactive icon tiles | `#E9EDF3` |
| Active icon tile, primary actions, and focus outline | `#005DEB` |
| Text and icons on cobalt | `#FFFFFF` |

Reserve cobalt for selection, focus, and primary actions such as **Read**. Let the covers supply the catalog's color. Put rule values in CSS custom properties in `static/css/base.css` as screens adopt this design.

## Typography

Use Lato for the catalog and Poppins for the sidebar. Sizes below are in pixels.

| Element | Family | Size / line height | Weight |
| --- | --- | --- | --- |
| JolMerl wordmark | Poppins | 22 / 28 | 700 |
| Sidebar label | Poppins | 13 / 20 | 400 inactive, 600 active |
| Catalog section heading | Lato | 16 / 22 | 400 |
| Book title | Lato | 12 / 16 | 700 |
| Author name | Lato | 11 / 14 | 400 |

## Sidebar

- Start with a 200 px sidebar on desktop. Place the JolMerl wordmark above the navigation.
- Use **Discover**, **Playlist**, **Reading History**, and **Write a Book** for the main group. Show **Admin** when available to the signed-in user. Place **Log out** in a lower group separated by a divider.
- Use matching outline icons. Give the current page a white icon on a cobalt tile and a semibold label. Give inactive icons pale gray tiles. Mark the current link with `aria-current="page"`.
- On narrow screens, move navigation above the catalog so the book grid can use the available width. Keep route labels and the current page visible.
- On browsers that expose a dual-screen hinge, place navigation and content in separate viewport segments. Keep sign-in within one segment when the screens are side by side.

## Small screens and touch

- Keep the search field on its own row when space is tight. Let filters, reader controls, and book actions fit within the available width.
- Use at least 44 px for touch form controls and primary buttons. Respect the device safe-area insets and allow browser zoom.
- Keep the admin table scrollable inside its own region. Place PDF page controls above the embedded document and provide a link to open the PDF directly.

## Catalog and book details

- Put **Recently Added** first. Each catalog item has a portrait cover, title, and author. Place the metadata directly on the catalog background.
- Use a consistent 2:3 cover ratio, 4 px cover corners, and 12–14 px gaps between books. Let columns reflow with the available width.
- Use a single line for the title and author in the grid. If text truncates, keep the full title available in the link name and on the detail page.
- Make the cover and title a single link to book details. Give keyboard focus a visible outline. Keep actions available without hover.
- On book details, use **Read** or **Continue reading** as the primary action according to saved progress. Place **Add to playlist** beside it as a secondary action.
