# ND 7: Pažymių knygelė, 2 versija: moduliai. Šito failo keisti nereikia.
# Homework 7: The gradebook, version 2: modules. You don't need to change
# this file.

# knygele.c – biblioteka, main.c ją naudoja (kaip p07_laikas 7 temoje).
# knygele.c is a library and main.c uses it (like p07_laikas in topic 7).
add_library(nd07_knygele_lib STATIC knygele.c)
target_include_directories(nd07_knygele_lib PUBLIC .)
target_link_libraries(nd07_knygele_lib PUBLIC kursas_input)

add_executable(nd07_knygele main.c)
target_link_libraries(nd07_knygele PRIVATE nd07_knygele_lib)

# Funkcijų testai: testai.c kviečia funkcijas per knygele.h.
# Function tests: testai.c calls the functions through knygele.h.
kursas_unit_test(NAME nd07_funkcijos
                 SOURCES testai.c knygele.c
                 LIBS kursas_input
                 LABEL nd07)

# vidurkis(p, 0) pažeidžia prieš-sąlygą: tavo assert turi sustabdyti programą.
# vidurkis(p, 0) breaks the precondition: your assert must stop the program.
add_executable(nd07_salyga salyga.c knygele.c)
target_compile_options(nd07_salyga PRIVATE -UNDEBUG)
target_link_libraries(nd07_salyga PRIVATE kursas_input)
kursas_stop_test(NAME nd07_salyga
                 TARGET nd07_salyga
                 MESSAGE "vidurkis(p, 0) turi sustoti ties assert, kuris tikrina prieš-sąlygą kiek >= 1.\nvidurkis(p, 0) must stop at an assert that checks the precondition kiek >= 1."
                 LABEL nd07)

# Tie patys trys testai, kaip 6 temoje: programa elgiasi taip pat.
# The same three tests as in topic 6: the program behaves the same.
foreach(n 1 2 3)
    kursas_output_test(NAME nd07_knygele_${n}
                       TARGET nd07_knygele
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL nd07)
endforeach()

# knygele.h: Doxygen komentarai. / knygele.h: Doxygen comments.
kursas_file_test(NAME nd07_doxygen
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/knygele.h
                 REQUIRE "/**" "@file" "@brief" "@param" "@return" "@pre"
                 FORBID "TODO"
                 LABEL nd07)

kursas_file_test(NAME nd07_kontraktai
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/knygele.c
                 REQUIRE "knygele.h" "assert("
                 FORBID "TODO"
                 LABEL nd07)

kursas_file_test(NAME nd07_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.c
                 REQUIRE "knygele.h"
                 FORBID "TODO" "MAX_PAZYMIU 30"
                 LABEL nd07)
