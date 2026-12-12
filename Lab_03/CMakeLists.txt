cmake_minimum_required(VERSION 3.21)
project(Lab_03 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Threads REQUIRED)

add_executable(coin_sharing monety.cpp)
target_link_libraries(coin_sharing PRIVATE Threads::Threads)
