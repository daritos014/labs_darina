cmake_minimum_required(VERSION 3.10)
project(labs_darina LANGUAGES CXX)

add_subdirectory(lab1)
add_subdirectory(lab2)
add_subdirectory(lab4)
add_subdirectory(lab3)
add_subdirectory(lab5)
add_subdirectory(lab6)
add_subdirectory(lab7)
add_subdirectory(lab8)
add_subdirectory(exam1semestr)

add_custom_target(run_labs
    COMMAND $<TARGET_FILE:lab5>
    COMMAND $<TARGET_FILE:lab6>
    COMMAND $<TARGET_FILE:lab7>
    COMMAND $<TARGET_FILE:lab8>
    COMMENT "Running lab5, lab6, lab7, lab8"
)
add_dependencies(run_labs lab5 lab6 lab7 lab8)