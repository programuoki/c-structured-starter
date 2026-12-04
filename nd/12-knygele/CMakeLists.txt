# ND 12: Pažymių knygelė, 6 versija: dinaminė atmintis. Šito failo keisti nereikia.
# Homework 12: The gradebook, version 6: dynamic memory. You don't need to change
# this file.

# Tavo input.c iš nd/11-knygele. / Your input.c from nd/11-knygele.
add_library(nd12_input STATIC input.c)
target_include_directories(nd12_input PUBLIC .)

add_library(nd12_knygele_lib STATIC knygele.c)
target_include_directories(nd12_knygele_lib PUBLIC .)
target_link_libraries(nd12_knygele_lib PUBLIC nd12_input)

add_executable(nd12_knygele main.c)
target_link_libraries(nd12_knygele PRIVATE nd12_knygele_lib)

# Funkcijų testai. / Function tests.
kursas_unit_test(NAME nd12_funkcijos
                 SOURCES testai.c knygele.c
                 LIBS nd12_input
                 LABEL nd12)

# grupe_pridek(NULL, &s) pažeidžia prieš-sąlygą: tavo assert turi sustabdyti programą.
# grupe_pridek(NULL, &s) breaks the precondition: your assert must stop the program.
add_executable(nd12_salyga salyga.c knygele.c)
target_compile_options(nd12_salyga PRIVATE -UNDEBUG)
target_link_libraries(nd12_salyga PRIVATE nd12_input)
kursas_stop_test(NAME nd12_salyga
                 TARGET nd12_salyga
                 MESSAGE "grupe_pridek(NULL, &s) turi sustoti ties assert, kuris tikrina prieš-sąlygą g != NULL.\ngrupe_pridek(NULL, &s) must stop at an assert that checks the precondition g != NULL."
                 LABEL nd12)

# Visa programa, kiekvienas testas savo aplanke su savo knygele.txt.
# The whole program, each test in its own folder with its own knygele.txt.
set(t ${CMAKE_CURRENT_SOURCE_DIR}/tests)
# 1: failo dar nėra. / 1: no file yet.
kursas_output_test(NAME nd12_knygele_1
                   TARGET nd12_knygele
                   INPUT ${t}/1.in.txt
                   EXPECTED ${t}/1.expected.txt
                   DATA_NAME knygele.txt
                   SAVED ${t}/1.saved.txt
                   LABEL nd12)
# 2: failas su 11 studentų (daugiau nei MAX_STUDENTU), pridedamas 12-as.
# 2: a file with 11 students (more than MAX_STUDENTU), a 12th is added.
kursas_output_test(NAME nd12_knygele_2
                   TARGET nd12_knygele
                   INPUT ${t}/2.in.txt
                   EXPECTED ${t}/2.expected.txt
                   DATA_NAME knygele.txt
                   DATA ${t}/2.knygele.txt
                   SAVED ${t}/2.saved.txt
                   LABEL nd12)
# 3: sugadintas failas – programa sustoja ir jo neperrašo.
# 3: a broken file – the program stops and doesn't overwrite it.
kursas_output_test(NAME nd12_knygele_3
                   TARGET nd12_knygele
                   EXPECTED ${t}/3.expected.txt
                   DATA_NAME knygele.txt
                   DATA ${t}/3.knygele.txt
                   SAVED ${t}/3.knygele.txt
                   FAILS
                   LABEL nd12)

# input.h ir input.c – tavo, iš nd/11-knygele.
# input.h and input.c are yours, from nd/11-knygele.
kursas_file_test(NAME nd12_input
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/input.c
                 REQUIRE "fgets(" "getenv("
                 FORBID "TODO"
                 LABEL nd12)

kursas_file_test(NAME nd12_doxygen
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/knygele.h
                 REQUIRE "@file" "Studentas" "Klaida" "Grupe"
                 FORBID "TODO"
                 LABEL nd12)

# Dinaminė atmintis: realloc ir free. / Dynamic memory: realloc and free.
kursas_file_test(NAME nd12_atmintis
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/knygele.c
                 REQUIRE "assert(" "realloc(" "free(" "fclose("
                 FORBID "TODO" "fscanf(" "while (!feof("
                 LABEL nd12)

# main be MAX_STUDENTU ribos ir atlaisvina grupę.
# main has no MAX_STUDENTU limit and frees the group.
kursas_file_test(NAME nd12_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.c
                 REQUIRE "Grupe" "grupe_ikelk(" "grupe_issaugok(" "grupe_atlaisvink("
                 FORBID "TODO" "MAX_STUDENTU"
                 LABEL nd12)
