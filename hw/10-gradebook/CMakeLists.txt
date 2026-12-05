# Homework 10: The gradebook, version 4: structures. You don't need to change
# this file.

# Your input.c from hw/09-gradebook.
add_library(hw10_input STATIC input.c)
target_include_directories(hw10_input PUBLIC .)

add_library(hw10_gradebook_lib STATIC gradebook.c)
target_include_directories(hw10_gradebook_lib PUBLIC .)
target_link_libraries(hw10_gradebook_lib PUBLIC hw10_input)

add_executable(hw10_gradebook main.c)
target_link_libraries(hw10_gradebook PRIVATE hw10_gradebook_lib)

# Function tests.
course_unit_test(NAME hw10_functions
                 SOURCES unit_tests.c gradebook.c
                 LIBS hw10_input
                 LABEL hw10)

# best_student(s, 0) breaks the precondition: your assert must stop the program.
add_executable(hw10_precondition precondition.c gradebook.c)
target_compile_options(hw10_precondition PRIVATE -UNDEBUG)
target_link_libraries(hw10_precondition PRIVATE hw10_input)
course_stop_test(NAME hw10_precondition
                 TARGET hw10_precondition
                 MESSAGE "best_student(s, 0) must stop at an assert that checks the precondition n >= 1."
                 LABEL hw10)

# The whole program.
foreach(n 1 2 3)
    course_output_test(NAME hw10_gradebook_${n}
                       TARGET hw10_gradebook
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL hw10)
endforeach()

# input.h and input.c are yours, from hw/09-gradebook.
course_file_test(NAME hw10_input
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/input.c
                 REQUIRE "fgets(" "getenv("
                 FORBID "TODO"
                 LABEL hw10)

course_file_test(NAME hw10_doxygen
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/gradebook.h
                 REQUIRE "@file" "typedef struct" "Student"
                 FORBID "TODO"
                 LABEL hw10)

course_file_test(NAME hw10_contracts
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/gradebook.c
                 REQUIRE "assert(" "->"
                 FORBID "TODO"
                 LABEL hw10)

course_file_test(NAME hw10_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.c
                 REQUIRE "Student" "sort_by_name(" "find_student("
                 FORBID "TODO"
                 LABEL hw10)
