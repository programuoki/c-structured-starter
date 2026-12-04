# ND 3: Egzamino rezultatai. Šito failo keisti nereikia.
# Homework 3: Exam results. You don't need to change this file.
add_executable(nd03_rezultatai main.c)
target_link_libraries(nd03_rezultatai PRIVATE kursas_input)

# 1: įprasta grupė ir vieni netinkami taškai. 2: netinkamas studentų
# skaičius, ribos 0 ir 100. / 1: a usual group and one invalid score.
# 2: an invalid number of students, the limits 0 and 100.
kursas_output_test(NAME nd03_rezultatai_1
                   TARGET nd03_rezultatai
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.expected.txt
                   LABEL nd03)

kursas_output_test(NAME nd03_rezultatai_2
                   TARGET nd03_rezultatai
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.expected.txt
                   LABEL nd03)
