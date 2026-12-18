cmake_minimum_required(VERSION 3.21)
project(Lab_07 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(UDPServer udp_server.cpp)
add_executable(UDPClient udp_client.cpp)
add_executable(TCPServer tcp_server.cpp)
add_executable(TCPClient tcp_client.cpp)
