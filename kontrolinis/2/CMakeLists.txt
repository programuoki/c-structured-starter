# Kontrolinis 2: dvi pasiruošimo užduotys. Šito failo keisti nereikia.
# Taškų jos neskaičiuoja: tai tik pasitikrinimas.
# Practice test 2: two practice tasks. You don't need to change this file.
# They give no points: they are only for checking yourself.
add_executable(k2_zodziai zodziai.c)
target_link_libraries(k2_zodziai PRIVATE kursas_input)

add_executable(k2_prekes prekes.c)
# prekes.txt – pavyzdys ▶ paleidimui (testai naudoja savo failus).
# prekes.txt – a sample for running with ▶ (the tests use their own files).
kursas_duomenys(prekes.txt)

# zodziai 1: sakinys su skyrybos ženklais. 2: tarpai ir lietuviškos raidės.
# zodziai 1: a sentence with punctuation. 2: spaces and Lithuanian letters.
foreach(n 1 2)
    kursas_output_test(NAME k2_zodziai_${n}
                       TARGET k2_zodziai
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/zodziai-${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/zodziai-${n}.expected.txt
                       LABEL k2)
endforeach()

# prekes 1: šešios prekės. 2: bloga 3 eilutė. 3: failo nėra.
# prekes 1: six items. 2: a bad line 3. 3: no file.
kursas_output_test(NAME k2_prekes_1
                   TARGET k2_prekes
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/prekes-1.expected.txt
                   DATA_NAME prekes.txt
                   DATA ${CMAKE_CURRENT_SOURCE_DIR}/tests/prekes-1.txt
                   LABEL k2)
kursas_output_test(NAME k2_prekes_2
                   TARGET k2_prekes
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/prekes-2.expected.txt
                   DATA_NAME prekes.txt
                   DATA ${CMAKE_CURRENT_SOURCE_DIR}/tests/prekes-2.txt
                   FAILS
                   LABEL k2)
kursas_output_test(NAME k2_prekes_3
                   TARGET k2_prekes
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/prekes-3.expected.txt
                   DATA_NAME prekes.txt
                   FAILS
                   LABEL k2)

kursas_file_test(NAME k2_zodziai_kontraktai
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/zodziai.c
                 REQUIRE "assert("
                 FORBID "TODO"
                 LABEL k2)
kursas_file_test(NAME k2_prekes_kontraktai
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/prekes.c
                 REQUIRE "assert(" "realloc(" "free(" "fclose("
                 FORBID "TODO" "fscanf(" "MAX_PREKIU"
                 LABEL k2)
