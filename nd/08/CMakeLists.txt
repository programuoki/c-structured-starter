# ND 8: Spalvos. Šito failo keisti nereikia.
# Homework 8: Colours. You don't need to change this file.
add_executable(nd08_spalvos main.c spalvos.c)
target_link_libraries(nd08_spalvos PRIVATE kursas_input)

# Funkcijų testai su assert: testai.c. / Function tests with assert: testai.c.
kursas_unit_test(NAME nd08_funkcijos
                 SOURCES testai.c spalvos.c
                 LABEL nd08)

# supakuok(256, 0, 0) pažeidžia prieš-sąlygą: tavo assert turi sustabdyti programą.
# supakuok(256, 0, 0) breaks the precondition: your assert must stop the program.
add_executable(nd08_salyga salyga.c spalvos.c)
target_compile_options(nd08_salyga PRIVATE -UNDEBUG)
kursas_stop_test(NAME nd08_salyga
                 TARGET nd08_salyga
                 MESSAGE "supakuok(256, 0, 0) turi sustoti ties assert, kuris tikrina prieš-sąlygą r <= MAX_DEDAMOJI.\nsupakuok(256, 0, 0) must stop at an assert that checks the precondition r <= MAX_DEDAMOJI."
                 LABEL nd08)

# 1: oranžinė. 2: netinkama įvestis, tada juoda. 3: #123456.
# 1: orange. 2: invalid input, then black. 3: #123456.
foreach(n 1 2 3)
    kursas_output_test(NAME nd08_spalvos_${n}
                       TARGET nd08_spalvos
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL nd08)
endforeach()

kursas_file_test(NAME nd08_kontraktai
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/spalvos.c
                 REQUIRE "assert(" "<<" ">>"
                 FORBID "TODO"
                 LABEL nd08)

kursas_file_test(NAME nd08_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.c
                 REQUIRE "isskaidyk(" "sukeisk_rb(&"
                 FORBID "TODO"
                 LABEL nd08)
