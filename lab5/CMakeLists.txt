cmake_minimum_required(VERSION 3.10)
project(lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab5 main.cpp functions.cpp)

add_custom_target(run_lab5
    COMMAND $<TARGET_FILE:lab5>
    COMMENT "Running lab5"
)
add_dependencies(run_lab5 lab5)
