cmake_minimum_required(VERSION 3.10)
project(lab8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab8 main.cpp)

add_custom_target(run_lab8
    COMMAND $<TARGET_FILE:lab8>
    COMMENT "Running lab8"
)
add_dependencies(run_lab8 lab8)
