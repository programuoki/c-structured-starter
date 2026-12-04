# ND 9: Pažymių knygelė, 3 versija: vardas ir savas input.h. Šito failo
# keisti nereikia.
# Homework 9: The gradebook, version 3: the name and your own input.h. You
# don't need to change this file.

# Tavo input.c – biblioteka nd09_input. kursas_input čia nebenaudojama.
# Your input.c is the nd09_input library. kursas_input isn't used here.
add_library(nd09_input STATIC input.c)
target_include_directories(nd09_input PUBLIC .)

add_library(nd09_knygele_lib STATIC knygele.c)
target_include_directories(nd09_knygele_lib PUBLIC .)
target_link_libraries(nd09_knygele_lib PUBLIC nd09_input)

add_executable(nd09_knygele main.c)
target_link_libraries(nd09_knygele PRIVATE nd09_knygele_lib)

# Aidas: su KURSAS_ECHO=1 read_line ir read_int parodo, ką perskaitė.
# Echo: with KURSAS_ECHO=1 read_line and read_int show what they read.
add_executable(nd09_aidas aidas.c)
target_link_libraries(nd09_aidas PRIVATE nd09_input)
kursas_output_test(NAME nd09_aidas
                   TARGET nd09_aidas
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/aidas.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/aidas.expected.txt
                   MESSAGE "Tavo read_line ir read_int turi parodyti perskaitytą eilutę, kai KURSAS_ECHO=1.\nYour read_line must echo input when KURSAS_ECHO=1 (and so must read_int)."
                   LABEL nd09)

# Netinkamos eilutės atmetamos, klausiama iš naujo.
# Unfit lines are refused and asked again.
add_executable(nd09_ivestis ivestis.c)
target_link_libraries(nd09_ivestis PRIVATE nd09_input)
kursas_output_test(NAME nd09_ivestis
                   TARGET nd09_ivestis
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/ivestis.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/ivestis.expected.txt
                   LABEL nd09)

# Funkcijų testai. / Function tests.
kursas_unit_test(NAME nd09_funkcijos
                 SOURCES testai.c knygele.c
                 LIBS nd09_input
                 LABEL nd09)

# inicialai(..., 0) pažeidžia prieš-sąlygą: tavo assert turi sustabdyti programą.
# inicialai(..., 0) breaks the precondition: your assert must stop the program.
add_executable(nd09_salyga salyga.c knygele.c)
target_compile_options(nd09_salyga PRIVATE -UNDEBUG)
target_link_libraries(nd09_salyga PRIVATE nd09_input)
kursas_stop_test(NAME nd09_salyga
                 TARGET nd09_salyga
                 MESSAGE "inicialai(..., 0) turi sustoti ties assert, kuris tikrina prieš-sąlygą dydis >= 1.\ninicialai(..., 0) must stop at an assert that checks the precondition dydis >= 1."
                 LABEL nd09)

# Visa programa. / The whole program.
foreach(n 1 2 3)
    kursas_output_test(NAME nd09_knygele_${n}
                       TARGET nd09_knygele
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL nd09)
endforeach()

# input.c: fgets, strtol, strtod, aidas (getenv) ir kontraktai; be scanf.
# input.c: fgets, strtol, strtod, the echo (getenv) and contracts; no scanf.
kursas_file_test(NAME nd09_input_c
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/input.c
                 REQUIRE "fgets(" "strtol(" "strtod(" "getenv(" "assert("
                 FORBID "TODO" "scanf("
                 LABEL nd09)

kursas_file_test(NAME nd09_doxygen
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/input.h
                 REQUIRE "/**" "@file" "@brief" "@param" "@return" "@pre"
                 FORBID "TODO"
                 LABEL nd09)

kursas_file_test(NAME nd09_knygele_h
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/knygele.h
                 REQUIRE "@file" "MAX_VARDO" "inicialai("
                 FORBID "TODO"
                 LABEL nd09)

kursas_file_test(NAME nd09_kontraktai
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/knygele.c
                 REQUIRE "assert("
                 FORBID "TODO"
                 LABEL nd09)

kursas_file_test(NAME nd09_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.c
                 REQUIRE "read_line(" "ar_vardas(" "inicialai("
                 FORBID "TODO"
                 LABEL nd09)
