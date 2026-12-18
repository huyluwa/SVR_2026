cmake_minimum_required(VERSION 3.21)
project(Lab_05 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Threads REQUIRED)

add_executable(three_gluttons tolstyaki.cpp)
target_link_libraries(three_gluttons PRIVATE Threads::Threads)
