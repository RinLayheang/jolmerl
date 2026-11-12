# Dependencies not installed

`crow_all.h` is an explicit placeholder, not a usable Crow distribution. Replace it with a version-pinned official Crow amalgamated header and place compatible standalone Asio headers under `asio/`. Preserve dependency licenses. Current CMake builds only the console scaffold and does not include this placeholder.

The backend team should select compatible versions and wire them into CMake before adding the server. No third-party dependency has been installed by this structure change.
