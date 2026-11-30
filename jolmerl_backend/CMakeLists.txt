cmake_minimum_required(VERSION 3.18)
project(JolmerlBackend VERSION 0.1.0 LANGUAGES CXX)

# Writes build/compile_commands.json so the editor (clangd) sees the same settings as the build.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()
find_package(Threads REQUIRED)
FetchContent_Declare(crow
  URL https://codeload.github.com/CrowCpp/Crow/tar.gz/refs/tags/v1.2.1
  URL_HASH SHA256=552f2e447adf70ed4c667d6f82db53dfc70710b50431004ab1405f5b53f04c30
  SOURCE_SUBDIR jolmerl-headers-only)
FetchContent_Declare(asio
  URL https://codeload.github.com/chriskohlhoff/asio/tar.gz/refs/tags/asio-1-30-2
  URL_HASH SHA256=755bd7f85a4b269c67ae0ea254907c078d408cce8e1a352ad2ed664d233780e8
  SOURCE_SUBDIR jolmerl-headers-only)
FetchContent_MakeAvailable(crow asio)

# Admin.cpp is left out for now: Admin.h does not compile (isAdmin is marked
# override, but User::isAdmin is not virtual). Add it back when that is fixed.
add_executable(jolmerl_backend src/main.cpp
  src/routes/WebUtils.cpp src/routes/BookView.cpp src/routes/TeamApiPreview.cpp
  src/routes/BookRoutes.cpp src/routes/AuthRoutes.cpp src/routes/ReaderRoutes.cpp
  src/routes/HistoryRoutes.cpp src/routes/PlaylistRoutes.cpp src/routes/AdminRoutes.cpp
  src/models/Book.cpp src/models/User.cpp)
target_include_directories(jolmerl_backend PRIVATE src)
target_include_directories(jolmerl_backend SYSTEM PRIVATE
  "${crow_SOURCE_DIR}/include" "${asio_SOURCE_DIR}/asio/include")
target_compile_definitions(jolmerl_backend PRIVATE ASIO_STANDALONE
  "JOLMERL_FRONTEND_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/../jolmerl_frontend\""
  "CROW_STATIC_DIRECTORY=\"${CMAKE_CURRENT_SOURCE_DIR}/../jolmerl_frontend/static/\"")
target_link_libraries(jolmerl_backend PRIVATE Threads::Threads)
if(WIN32)
  target_compile_definitions(jolmerl_backend PRIVATE _WIN32_WINNT=0x0A00)
  target_link_libraries(jolmerl_backend PRIVATE ws2_32 mswsock)
endif()
target_compile_features(jolmerl_backend PRIVATE cxx_std_17)
set_target_properties(jolmerl_backend PROPERTIES CXX_EXTENSIONS OFF)
if(MSVC)
  target_compile_options(jolmerl_backend PRIVATE /W4 /permissive-)
else()
  target_compile_options(jolmerl_backend PRIVATE -Wall -Wextra -Wpedantic)
endif()
