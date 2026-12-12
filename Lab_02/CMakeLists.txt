cmake_minimum_required(VERSION 3.21)
project(Lab_02 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Threads REQUIRED)

add_executable(s_mutex potoki.cpp)
target_link_libraries(s_mutex PRIVATE Threads::Threads)

add_executable(bez_mutex potoki.cpp)
target_compile_definitions(bez_mutex PRIVATE BEZ_MUTEX)
target_link_libraries(bez_mutex PRIVATE Threads::Threads)
