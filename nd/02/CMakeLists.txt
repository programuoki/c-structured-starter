# ND 2: Semestro suvestinė. Šito failo keisti nereikia.
# Homework 2: The semester summary. You don't need to change this file.
add_executable(nd02_suvestine main.c)
target_link_libraries(nd02_suvestine PRIVATE kursas_input)

# Du testai su skirtinga įvestimi: programa turi skaičiuoti, ne spausdinti
# vieno atsakymo. / Two tests with different input: the program has to
# calculate, not print one answer.
kursas_output_test(NAME nd02_suvestine_1
                   TARGET nd02_suvestine
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.expected.txt
                   LABEL nd02)

kursas_output_test(NAME nd02_suvestine_2
                   TARGET nd02_suvestine
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.expected.txt
                   LABEL nd02)
