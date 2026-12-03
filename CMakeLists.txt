
cmake_minimum_required(VERSION 3.16)
project(FastCrypt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(PkgConfig REQUIRED )
pkg_check_modules(SODIUM REQUIRED IMPORTED_TARGET libsodium)
add_executable(app
    src/main.cpp
    src/file_manager.cpp
    src/crypto.cpp
    src/checkNewPass.cpp
)
target_include_directories(app PRIVATE include)
target_link_libraries(app PRIVATE PkgConfig::SODIUM)
