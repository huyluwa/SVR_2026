cmake_minimum_required(VERSION 3.21)
project(Lab_06 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Threads REQUIRED)

add_executable(coroutine_number coroutine_number.cpp)
add_executable(coroutine_progress coroutine_progress.cpp)
target_link_libraries(coroutine_progress PRIVATE Threads::Threads)
