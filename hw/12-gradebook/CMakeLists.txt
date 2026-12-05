# Homework 12: The gradebook, version 6: dynamic memory. You don't need to change
# this file.

# Your input.c from hw/11-gradebook.
add_library(hw12_input STATIC input.c)
target_include_directories(hw12_input PUBLIC .)

add_library(hw12_gradebook_lib STATIC gradebook.c)
target_include_directories(hw12_gradebook_lib PUBLIC .)
target_link_libraries(hw12_gradebook_lib PUBLIC hw12_input)

add_executable(hw12_gradebook main.c)
target_link_libraries(hw12_gradebook PRIVATE hw12_gradebook_lib)

# Function tests.
course_unit_test(NAME hw12_functions
                 SOURCES unit_tests.c gradebook.c
                 LIBS hw12_input
                 LABEL hw12)

# group_add(NULL, &s) breaks the precondition: your assert must stop the program.
add_executable(hw12_precondition precondition.c gradebook.c)
target_compile_options(hw12_precondition PRIVATE -UNDEBUG)
target_link_libraries(hw12_precondition PRIVATE hw12_input)
course_stop_test(NAME hw12_precondition
                 TARGET hw12_precondition
                 MESSAGE "group_add(NULL, &s) must stop at an assert that checks the precondition g != NULL."
                 LABEL hw12)

# The whole program, each test in its own folder with its own gradebook.txt.
set(t ${CMAKE_CURRENT_SOURCE_DIR}/tests)
# 1: no file yet.
course_output_test(NAME hw12_gradebook_1
                   TARGET hw12_gradebook
                   INPUT ${t}/1.in.txt
                   EXPECTED ${t}/1.expected.txt
                   DATA_NAME gradebook.txt
                   SAVED ${t}/1.saved.txt
                   LABEL hw12)
# 2: a file with 11 students (more than MAX_STUDENTS), a 12th is added.
course_output_test(NAME hw12_gradebook_2
                   TARGET hw12_gradebook
                   INPUT ${t}/2.in.txt
                   EXPECTED ${t}/2.expected.txt
                   DATA_NAME gradebook.txt
                   DATA ${t}/2.gradebook.txt
                   SAVED ${t}/2.saved.txt
                   LABEL hw12)
# 3: a broken file - the program stops and doesn't overwrite it.
course_output_test(NAME hw12_gradebook_3
                   TARGET hw12_gradebook
                   EXPECTED ${t}/3.expected.txt
                   DATA_NAME gradebook.txt
                   DATA ${t}/3.gradebook.txt
                   SAVED ${t}/3.gradebook.txt
                   FAILS
                   LABEL hw12)

# input.h and input.c are yours, from hw/11-gradebook.
course_file_test(NAME hw12_input
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/input.c
                 REQUIRE "fgets(" "getenv("
                 FORBID "TODO"
                 LABEL hw12)

course_file_test(NAME hw12_doxygen
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/gradebook.h
                 REQUIRE "@file" "Student" "Error" "Group"
                 FORBID "TODO"
                 LABEL hw12)

# Dynamic memory: realloc and free.
course_file_test(NAME hw12_memory
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/gradebook.c
                 REQUIRE "assert(" "realloc(" "free(" "fclose("
                 FORBID "TODO" "fscanf(" "while (!feof("
                 LABEL hw12)

# main has no MAX_STUDENTS limit and frees the group.
course_file_test(NAME hw12_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.c
                 REQUIRE "Group" "group_load(" "group_save(" "group_free("
                 FORBID "TODO" "MAX_STUDENTS"
                 LABEL hw12)
