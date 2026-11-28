cmake_minimum_required(VERSION 3.10)
project(lab7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab7 main.cpp)

add_custom_target(run_lab7
    COMMAND $<TARGET_FILE:lab7>
    COMMENT "Running lab7"
)
add_dependencies(run_lab7 lab7)
