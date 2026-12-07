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

# Core code: no Crow. The server and the console test both use it.
add_library(jolmerl_core STATIC
  src/models/Book.cpp src/models/User.cpp src/models/Admin.cpp
  src/ds/Library.cpp src/ds/History.cpp src/ds/Playlist.cpp src/storage/FileManager.cpp
  src/storage/AccountStore.cpp
  src/utils/PasswordHash.cpp)
target_include_directories(jolmerl_core PUBLIC src)
target_compile_features(jolmerl_core PUBLIC cxx_std_17)
if(WIN32)
  target_link_libraries(jolmerl_core PUBLIC bcrypt) # Windows hashing and random numbers
endif()

# Console tests: build, then run  ctest --test-dir build --output-on-failure
enable_testing()
foreach(name storage library history history_ops playlist book)
  add_executable(test_${name} tests/test_${name}.cpp)
  target_link_libraries(test_${name} PRIVATE jolmerl_core)
  add_test(NAME ${name} COMMAND test_${name})
endforeach()

add_executable(jolmerl_backend src/main.cpp
  src/routes/WebUtils.cpp src/routes/Multipart.cpp src/routes/BookView.cpp
  src/routes/TeamApi.cpp
  src/routes/BookRoutes.cpp src/routes/AuthRoutes.cpp src/routes/ReaderRoutes.cpp
  src/routes/HistoryRoutes.cpp src/routes/PlaylistRoutes.cpp src/routes/AdminRoutes.cpp src/routes/WriteRoutes.cpp src/routes/AvatarRoutes.cpp src/routes/ProfileRoutes.cpp)
target_link_libraries(jolmerl_backend PRIVATE jolmerl_core)
target_include_directories(jolmerl_backend PRIVATE src)
target_include_directories(jolmerl_backend SYSTEM PRIVATE
  "${crow_SOURCE_DIR}/include" "${asio_SOURCE_DIR}/asio/include")
target_compile_definitions(jolmerl_backend PRIVATE ASIO_STANDALONE
  "JOLMERL_FRONTEND_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/../jolmerl_frontend\""
  "JOLMERL_DATA_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/data\""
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
