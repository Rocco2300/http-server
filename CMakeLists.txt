cmake_minimum_required(VERSION 3.30)
project(http_server)

set(CMAKE_CXX_STANDARD 20)

add_executable(http_server main.cpp)

target_link_libraries(http_server PRIVATE ws2_32)
