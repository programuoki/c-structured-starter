# ND 6: Pažymių knygelė, 1 versija. Šito failo keisti nereikia.
# Homework 6: The gradebook, version 1. You don't need to change this file.
add_executable(nd06_knygele main.c)
target_link_libraries(nd06_knygele PRIVATE kursas_input)

# 1: penki pažymiai ir paieška. 2: netinkama įvestis. 3: vienas pažymys.
# 1: five grades and searching. 2: invalid input. 3: a single grade.
foreach(n 1 2 3)
    kursas_output_test(NAME nd06_knygele_${n}
                       TARGET nd06_knygele
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL nd06)
endforeach()

kursas_file_test(NAME nd06_kontraktai
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.c
                 REQUIRE "assert("
                 FORBID "TODO"
                 LABEL nd06)
