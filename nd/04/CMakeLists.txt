# ND 4: Stipendija. Šito failo keisti nereikia.
# Homework 4: The scholarship. You don't need to change this file.
add_executable(nd04_stipendija main.c)
target_link_libraries(nd04_stipendija PRIVATE kursas_input)

kursas_output_test(NAME nd04_stipendija_1
                   TARGET nd04_stipendija
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.expected.txt
                   LABEL nd04)

kursas_output_test(NAME nd04_stipendija_2
                   TARGET nd04_stipendija
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.expected.txt
                   LABEL nd04)

kursas_file_test(NAME nd04_derinimas
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/DERINIMAS.md
                 REQUIRE "## 1 klaida" "## 2 klaida" "## 3 klaida"
                 FORBID "TODO"
                 LABEL nd04)
