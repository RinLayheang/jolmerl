# Crow and Asio

CMake FetchContent downloads Crow v1.2.1 and standalone Asio 1.30.2 using the archive hashes in `CMakeLists.txt`. The build consumes the upstream headers and preserves the license files in the fetched source trees.

If CMake's downloader lacks a trusted CA bundle, set `-DCMAKE_TLS_CAINFO=<trusted-pem-path>` at configure time. Use forward slashes in the path on Windows. For an offline build, extract the pinned archives after verifying their hashes and set `-DFETCHCONTENT_SOURCE_DIR_CROW=<crow-source-root>` and `-DFETCHCONTENT_SOURCE_DIR_ASIO=<asio-source-root>`. The roots should contain `include/crow.h` and `asio/include/asio.hpp`, respectively.
