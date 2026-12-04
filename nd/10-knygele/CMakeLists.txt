# ND 10: Pažymių knygelė, 4 versija: struktūros. Šito failo keisti nereikia.
# Homework 10: The gradebook, version 4: structures. You don't need to change
# this file.

# Tavo input.c iš nd/09-knygele. / Your input.c from nd/09-knygele.
add_library(nd10_input STATIC input.c)
target_include_directories(nd10_input PUBLIC .)

add_library(nd10_knygele_lib STATIC knygele.c)
target_include_directories(nd10_knygele_lib PUBLIC .)
target_link_libraries(nd10_knygele_lib PUBLIC nd10_input)

add_executable(nd10_knygele main.c)
target_link_libraries(nd10_knygele PRIVATE nd10_knygele_lib)

# Funkcijų testai. / Function tests.
kursas_unit_test(NAME nd10_funkcijos
                 SOURCES testai.c knygele.c
                 LIBS nd10_input
                 LABEL nd10)

# geriausias(s, 0) pažeidžia prieš-sąlygą: tavo assert turi sustabdyti programą.
# geriausias(s, 0) breaks the precondition: your assert must stop the program.
add_executable(nd10_salyga salyga.c knygele.c)
target_compile_options(nd10_salyga PRIVATE -UNDEBUG)
target_link_libraries(nd10_salyga PRIVATE nd10_input)
kursas_stop_test(NAME nd10_salyga
                 TARGET nd10_salyga
                 MESSAGE "geriausias(s, 0) turi sustoti ties assert, kuris tikrina prieš-sąlygą n >= 1.\ngeriausias(s, 0) must stop at an assert that checks the precondition n >= 1."
                 LABEL nd10)

# Visa programa. / The whole program.
foreach(n 1 2 3)
    kursas_output_test(NAME nd10_knygele_${n}
                       TARGET nd10_knygele
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL nd10)
endforeach()

# input.h ir input.c – tavo, iš nd/09-knygele.
# input.h and input.c are yours, from nd/09-knygele.
kursas_file_test(NAME nd10_input
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/input.c
                 REQUIRE "fgets(" "getenv("
                 FORBID "TODO"
                 LABEL nd10)

kursas_file_test(NAME nd10_doxygen
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/knygele.h
                 REQUIRE "@file" "typedef struct" "Studentas"
                 FORBID "TODO"
                 LABEL nd10)

kursas_file_test(NAME nd10_kontraktai
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/knygele.c
                 REQUIRE "assert(" "->"
                 FORBID "TODO"
                 LABEL nd10)

kursas_file_test(NAME nd10_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.c
                 REQUIRE "Studentas" "rikiuok_pagal_varda(" "rask_studenta("
                 FORBID "TODO"
                 LABEL nd10)
