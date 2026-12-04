# ND 1: Kvitas. Šito failo keisti nereikia.
# Homework 1: Receipt. You don't need to change this file.
add_executable(nd01_kvitas main.c)

kursas_output_test(NAME nd01_kvitas
                   TARGET nd01_kvitas
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/expected.txt
                   LABEL nd01)

kursas_file_test(NAME nd01_algoritmas
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/ALGORITMAS.md
                 REQUIRE "```mermaid" "flowchart"
                 FORBID "TODO"
                 LABEL nd01)
