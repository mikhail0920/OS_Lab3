cmake_minimum_required(VERSION 3.10)
project(lab3)

set(CMAKE_C_STANDARD 11)

add_executable(parent src/parent.c)
add_executable(child src/child.c)

if(WIN32)
    target_link_libraries(parent PRIVATE kernel32)
    target_link_libraries(child PRIVATE kernel32)
endif()