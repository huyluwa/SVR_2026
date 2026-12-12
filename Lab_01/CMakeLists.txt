cmake_minimum_required(VERSION 3.21)
project(Lab_01 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Threads REQUIRED)

add_executable(razminka razminka.cpp)
add_executable(uprazhnenie_1 uprazhnenie_1.cpp)
add_executable(uprazhnenie_2 uprazhnenie_2.cpp)
target_link_libraries(uprazhnenie_2 PRIVATE Threads::Threads)
