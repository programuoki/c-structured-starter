# ND 11: Pažymių knygelė, 5 versija: failas. Šito failo keisti nereikia.
# Homework 11: The gradebook, version 5: a file. You don't need to change
# this file.

# Tavo input.c iš nd/10-knygele. / Your input.c from nd/10-knygele.
add_library(nd11_input STATIC input.c)
target_include_directories(nd11_input PUBLIC .)

add_library(nd11_knygele_lib STATIC knygele.c)
target_include_directories(nd11_knygele_lib PUBLIC .)
target_link_libraries(nd11_knygele_lib PUBLIC nd11_input)

add_executable(nd11_knygele main.c)
target_link_libraries(nd11_knygele PRIVATE nd11_knygele_lib)

# Funkcijų testai. / Function tests.
kursas_unit_test(NAME nd11_funkcijos
                 SOURCES testai.c knygele.c
                 LIBS nd11_input
                 LABEL nd11)

# issaugok(..., -1) pažeidžia prieš-sąlygą: tavo assert turi sustabdyti programą.
# issaugok(..., -1) breaks the precondition: your assert must stop the program.
add_executable(nd11_salyga salyga.c knygele.c)
target_compile_options(nd11_salyga PRIVATE -UNDEBUG)
target_link_libraries(nd11_salyga PRIVATE nd11_input)
kursas_stop_test(NAME nd11_salyga
                 TARGET nd11_salyga
                 MESSAGE "issaugok(..., -1) turi sustoti ties assert, kuris tikrina prieš-sąlygą n >= 0.\nissaugok(..., -1) must stop at an assert that checks the precondition n >= 0."
                 LABEL nd11)

# Visa programa, kiekvienas testas savo aplanke su savo knygele.txt.
# The whole program, each test in its own folder with its own knygele.txt.
set(t ${CMAKE_CURRENT_SOURCE_DIR}/tests)
# 1: failo dar nėra. / 1: no file yet.
kursas_output_test(NAME nd11_knygele_1
                   TARGET nd11_knygele
                   INPUT ${t}/1.in.txt
                   EXPECTED ${t}/1.expected.txt
                   DATA_NAME knygele.txt
                   SAVED ${t}/1.saved.txt
                   LABEL nd11)
# 2: failas su dviem studentais, pridedamas trečias. / 2: two students, a third is added.
kursas_output_test(NAME nd11_knygele_2
                   TARGET nd11_knygele
                   INPUT ${t}/2.in.txt
                   EXPECTED ${t}/2.expected.txt
                   DATA_NAME knygele.txt
                   DATA ${t}/2.knygele.txt
                   SAVED ${t}/2.saved.txt
                   LABEL nd11)
# 3: sugadintas failas – programa sustoja ir jo neperrašo.
# 3: a broken file – the program stops and doesn't overwrite it.
kursas_output_test(NAME nd11_knygele_3
                   TARGET nd11_knygele
                   EXPECTED ${t}/3.expected.txt
                   DATA_NAME knygele.txt
                   DATA ${t}/3.knygele.txt
                   SAVED ${t}/3.knygele.txt
                   FAILS
                   LABEL nd11)

# input.h ir input.c – tavo, iš nd/10-knygele.
# input.h and input.c are yours, from nd/10-knygele.
kursas_file_test(NAME nd11_input
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/input.c
                 REQUIRE "fgets(" "getenv("
                 FORBID "TODO"
                 LABEL nd11)

kursas_file_test(NAME nd11_doxygen
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/knygele.h
                 REQUIRE "@file" "Studentas" "Klaida"
                 FORBID "TODO"
                 LABEL nd11)

# Klaidų kodai tikrinami: fopen ir fclose rezultatai.
# Error codes are checked: the results of fopen and fclose.
kursas_file_test(NAME nd11_klaidos
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/knygele.c
                 REQUIRE "assert(" "fopen(" "fclose(" "fgets("
                 FORBID "TODO" "fscanf(" "while (!feof("
                 LABEL nd11)

kursas_file_test(NAME nd11_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.c
                 REQUIRE "ikelk(" "issaugok(" "klaidos_tekstas(" "KN_NEATIDARYTA"
                 FORBID "TODO"
                 LABEL nd11)
