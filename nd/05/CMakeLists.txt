# ND 5: Skaičių funkcijos. Šito failo keisti nereikia.
# Homework 5: Number functions. You don't need to change this file.
add_executable(nd05_trupmena main.c funkcijos.c)
target_link_libraries(nd05_trupmena PRIVATE kursas_input)

# Funkcijų testai su assert: testai.c. / Function tests with assert: testai.c.
kursas_unit_test(NAME nd05_funkcijos
                 SOURCES testai.c funkcijos.c
                 LABEL nd05)

# dbd(-1, 5) pažeidžia prieš-sąlygą: tavo assert turi sustabdyti programą.
# dbd(-1, 5) breaks the precondition: your assert must stop the program.
add_executable(nd05_salyga salyga.c funkcijos.c)
target_compile_options(nd05_salyga PRIVATE -UNDEBUG)
kursas_stop_test(NAME nd05_salyga
                 TARGET nd05_salyga
                 MESSAGE "dbd(-1, 5) turi sustoti ties assert, kuris tikrina prieš-sąlygą a >= 0.\ndbd(-1, 5) must stop at an assert that checks the precondition a >= 0."
                 LABEL nd05)

# 1: suprastinama ir mišrusis skaičius. 2: netinkama įvestis, trupmena
# nesuprastinama. 3: skaitiklis 0 ir sveikasis skaičius.
# 1: simplified and a mixed number. 2: invalid input, nothing to simplify.
# 3: a numerator of 0 and a whole number.
foreach(n 1 2 3)
    kursas_output_test(NAME nd05_trupmena_${n}
                       TARGET nd05_trupmena
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL nd05)
endforeach()

kursas_file_test(NAME nd05_kontraktai
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/funkcijos.c
                 REQUIRE "assert("
                 FORBID "TODO"
                 LABEL nd05)
