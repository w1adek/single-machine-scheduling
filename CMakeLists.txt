cmake_minimum_required(VERSION 3.16)
project(rpq LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(rpq
    src/main.cpp
    src/loader.cpp
    src/cmax.cpp
    src/sort_r.cpp
    src/sort_rq.cpp
    src/schrage.cpp
    src/schrage_pmtn.cpp
    src/carlier.cpp
)

target_include_directories(rpq PRIVATE include)
