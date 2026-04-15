cmake_minimum_required(VERSION 3.16)
project(int128 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(int128 INTERFACE)
target_include_directories(int128 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(main examples/main.cpp)
target_link_libraries(main PRIVATE int128)
