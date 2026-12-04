# Kontrolinis 1: dvi pasiruošimo užduotys. Šito failo keisti nereikia.
# Taškų jos neskaičiuoja: tai tik pasitikrinimas.
# Practice test 1: two practice tasks. You don't need to change this file.
# They give no points: they are only for checking yourself.
add_executable(k1_eilute eilute.c)
target_link_libraries(k1_eilute PRIVATE kursas_input)

add_executable(k1_seka seka.c)
target_link_libraries(k1_seka PRIVATE kursas_input)

# eilute 1: šeši skaičiai. 2: netinkamas kiekis ir vienas skaičius.
# seka 1: ilgiausia seka viduryje. 2: vienodo ilgio sekos ir mažėjantys.
# eilute 1: six numbers. 2: an invalid count and a single number.
# seka 1: the longest run in the middle. 2: runs of equal length, falling.
foreach(uzd eilute seka)
    foreach(n 1 2)
        kursas_output_test(NAME k1_${uzd}_${n}
                           TARGET k1_${uzd}
                           INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${uzd}-${n}.in.txt
                           EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${uzd}-${n}.expected.txt
                           LABEL k1)
    endforeach()
    kursas_file_test(NAME k1_${uzd}_kontraktai
                     FILE ${CMAKE_CURRENT_SOURCE_DIR}/${uzd}.c
                     REQUIRE "assert("
                     FORBID "TODO"
                     LABEL k1)
endforeach()
