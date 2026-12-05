# Homework 9: The gradebook, version 3: the name and your own input.h. You
# don't need to change this file.

# Your input.c is the hw09_input library. course_input isn't used here.
add_library(hw09_input STATIC input.c)
target_include_directories(hw09_input PUBLIC .)

add_library(hw09_gradebook_lib STATIC gradebook.c)
target_include_directories(hw09_gradebook_lib PUBLIC .)
target_link_libraries(hw09_gradebook_lib PUBLIC hw09_input)

add_executable(hw09_gradebook main.c)
target_link_libraries(hw09_gradebook PRIVATE hw09_gradebook_lib)

# Echo: with INPUT_ECHO=1 read_line and read_int show what they read.
add_executable(hw09_echo echo.c)
target_link_libraries(hw09_echo PRIVATE hw09_input)
course_output_test(NAME hw09_echo
                   TARGET hw09_echo
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/echo.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/echo.expected.txt
                   MESSAGE "Your read_line must echo input when INPUT_ECHO=1 (and so must read_int)."
                   LABEL hw09)

# Unfit lines are refused and asked again.
add_executable(hw09_bad_input bad_input.c)
target_link_libraries(hw09_bad_input PRIVATE hw09_input)
course_output_test(NAME hw09_bad_input
                   TARGET hw09_bad_input
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/bad_input.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/bad_input.expected.txt
                   LABEL hw09)

# Function tests.
course_unit_test(NAME hw09_functions
                 SOURCES unit_tests.c gradebook.c
                 LIBS hw09_input
                 LABEL hw09)

# initials(..., 0) breaks the precondition: your assert must stop the program.
add_executable(hw09_precondition precondition.c gradebook.c)
target_compile_options(hw09_precondition PRIVATE -UNDEBUG)
target_link_libraries(hw09_precondition PRIVATE hw09_input)
course_stop_test(NAME hw09_precondition
                 TARGET hw09_precondition
                 MESSAGE "initials(..., 0) must stop at an assert that checks the precondition size >= 1."
                 LABEL hw09)

# The whole program.
foreach(n 1 2 3)
    course_output_test(NAME hw09_gradebook_${n}
                       TARGET hw09_gradebook
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL hw09)
endforeach()

# input.c: fgets, strtol, strtod, the echo (getenv) and contracts; no scanf.
course_file_test(NAME hw09_input_c
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/input.c
                 REQUIRE "fgets(" "strtol(" "strtod(" "getenv(" "assert("
                 FORBID "TODO" "scanf("
                 LABEL hw09)

course_file_test(NAME hw09_doxygen
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/input.h
                 REQUIRE "/**" "@file" "@brief" "@param" "@return" "@pre"
                 FORBID "TODO"
                 LABEL hw09)

course_file_test(NAME hw09_gradebook_h
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/gradebook.h
                 REQUIRE "@file" "MAX_NAME" "initials("
                 FORBID "TODO"
                 LABEL hw09)

course_file_test(NAME hw09_contracts
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/gradebook.c
                 REQUIRE "assert("
                 FORBID "TODO"
                 LABEL hw09)

course_file_test(NAME hw09_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.c
                 REQUIRE "read_line(" "is_name(" "initials("
                 FORBID "TODO"
                 LABEL hw09)
