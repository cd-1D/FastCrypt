
cmake_minimum_required(VERSION 3.16)
project(FastCrypt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(app
    src/main.cpp
    src/file_manager.cpp
)
target_include_directories(app PRIVATE include)