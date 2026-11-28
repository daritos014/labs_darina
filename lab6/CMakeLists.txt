cmake_minimum_required(VERSION 3.10)
project(lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab6 main.cpp)

add_custom_target(run_lab6
    COMMAND $<TARGET_FILE:lab6>
    COMMENT "Running lab6"
)
add_dependencies(run_lab6 lab6)
