# Testų pagalbinės funkcijos. Jas naudoja tests/ ir nd/NN/CMakeLists.txt.
# Test helpers, used by tests/ and nd/NN/CMakeLists.txt.

set(KURSAS_CMAKE_DIR ${CMAKE_CURRENT_LIST_DIR})

# Tuščias failas: programa be INPUT gauna tuščią įvestį, o ne laukia
# klaviatūros. / An empty file: a program without INPUT gets empty input
# instead of waiting for the keyboard.
set(KURSAS_EMPTY_INPUT ${CMAKE_BINARY_DIR}/kursas-empty-input.txt)
file(WRITE ${KURSAS_EMPTY_INPUT} "")

# kursas_output_test(NAME n TARGET t EXPECTED file [INPUT file] [MESSAGE text] LABEL l
#                    [DATA_NAME name [DATA file] [SAVED file]] [FAILS])
# Paleidžia programą ir lygina jos išvestį su EXPECTED failu. MESSAGE
# (nebūtinas) pasako, ką taisyti, jei išvestis nesutampa.
# DATA_NAME: programa dirba savo tuščiame aplanke; DATA ten nukopijuojamas
# vardu DATA_NAME, o SAVED lyginamas su tuo, ką programa įrašė į DATA_NAME.
# FAILS: programa turi baigtis klaidos kodu (ne 0).
# Runs the program and compares its output with the EXPECTED file. MESSAGE
# (optional) says what to fix when the output differs.
# DATA_NAME: the program works in its own empty folder; DATA is copied there
# as DATA_NAME, and SAVED is compared with what the program wrote to it.
# FAILS: the program must end with an error code (not 0).
function(kursas_output_test)
    cmake_parse_arguments(T "FAILS" "NAME;TARGET;EXPECTED;INPUT;MESSAGE;LABEL;DATA;DATA_NAME;SAVED"
                          "" ${ARGN})
    if(NOT T_INPUT)
        set(T_INPUT ${KURSAS_EMPTY_INPUT})
    endif()
    add_test(NAME ${T_NAME}
             COMMAND ${CMAKE_COMMAND}
                     -DNAME=${T_NAME}
                     -DPROGRAM=$<TARGET_FILE:${T_TARGET}>
                     -DEXPECTED=${T_EXPECTED}
                     -DINPUT=${T_INPUT}
                     "-DMESSAGE=${T_MESSAGE}"
                     "-DDATA=${T_DATA}"
                     "-DDATA_NAME=${T_DATA_NAME}"
                     "-DSAVED=${T_SAVED}"
                     -DFAILS=${T_FAILS}
                     -DWORKDIR=${CMAKE_CURRENT_BINARY_DIR}/${T_NAME}.d
                     -P ${KURSAS_CMAKE_DIR}/run_and_compare.cmake)
    set_tests_properties(${T_NAME} PROPERTIES LABELS "${T_LABEL}" TIMEOUT 10)
endfunction()

# kursas_file_test(NAME n FILE f LABEL l [REQUIRE text...] [FORBID text...])
# Tikrina, ar faile yra (REQUIRE) arba nėra (FORBID) nurodyto teksto.
# Checks that a file contains (REQUIRE) or does not contain (FORBID) text.
function(kursas_file_test)
    cmake_parse_arguments(T "" "NAME;FILE;LABEL" "REQUIRE;FORBID" ${ARGN})
    string(REPLACE ";" "|" require "${T_REQUIRE}")
    string(REPLACE ";" "|" forbid "${T_FORBID}")
    add_test(NAME ${T_NAME}
             COMMAND ${CMAKE_COMMAND}
                     -DNAME=${T_NAME}
                     -DFILE=${T_FILE}
                     "-DREQUIRE=${require}"
                     "-DFORBID=${forbid}"
                     -P ${KURSAS_CMAKE_DIR}/check_file.cmake)
    set_tests_properties(${T_NAME} PROPERTIES LABELS "${T_LABEL}" TIMEOUT 10)
endfunction()

# kursas_stop_test(NAME n TARGET t MESSAGE text LABEL l)
# Programa kviečia funkciją su netinkamais duomenimis: testas praeina tik tada,
# kai programa sustoja su klaida (pvz. assert prieš-sąlygai). MESSAGE pasako,
# ką taisyti, jei nesustojo.
# The program calls a function with invalid data: the test passes only when
# the program stops with an error (e.g. an assert on a precondition). MESSAGE
# says what to fix when it does not stop.
function(kursas_stop_test)
    cmake_parse_arguments(T "" "NAME;TARGET;MESSAGE;LABEL" "" ${ARGN})
    add_test(NAME ${T_NAME}
             COMMAND ${CMAKE_COMMAND}
                     -DNAME=${T_NAME}
                     -DPROGRAM=$<TARGET_FILE:${T_TARGET}>
                     "-DMESSAGE=${T_MESSAGE}"
                     -P ${KURSAS_CMAKE_DIR}/expect_stop.cmake)
    set_tests_properties(${T_NAME} PROPERTIES LABELS "${T_LABEL}" TIMEOUT 10)
endfunction()

# kursas_unit_test(NAME n SOURCES files... [LIBS libs...] LABEL l)
# Programa su assert() testais. assert veikia visada, ir Release režimu.
# A program with assert() tests. assert always works, in Release too.
function(kursas_unit_test)
    cmake_parse_arguments(T "" "NAME;LABEL" "SOURCES;LIBS" ${ARGN})
    add_executable(${T_NAME} ${T_SOURCES})
    target_compile_options(${T_NAME} PRIVATE -UNDEBUG)
    if(T_LIBS)
        target_link_libraries(${T_NAME} PRIVATE ${T_LIBS})
    endif()
    add_test(NAME ${T_NAME} COMMAND ${T_NAME})
    set_tests_properties(${T_NAME} PROPERTIES LABELS "${T_LABEL}" TIMEOUT 10)
endfunction()

# kursas_duomenys(failas...)
# Nukopijuoja programos duomenų failus ten, kur CLion ▶ ir Debug paleidžia
# programą – į build aplanką (build/debug arba cmake-build-debug) – ir dar
# šalia pačios programos. Nieko CLion'e nustatyti nereikia. Pakeitus failą,
# kitas Build nukopijuoja jį iš naujo; keisk originalą, ne kopiją.
# Copies a program's data files to where CLion's ▶ and Debug run it – the
# build folder (build/debug or cmake-build-debug) – and next to the program
# too. Nothing needs setting in CLion. When the file changes, the next Build
# copies it again; edit the original, not the copy.
function(kursas_duomenys)
    foreach(failas ${ARGN})
        get_filename_component(vardas ${failas} NAME)
        configure_file(${failas} ${CMAKE_BINARY_DIR}/${vardas} COPYONLY)
        configure_file(${failas} ${CMAKE_CURRENT_BINARY_DIR}/${vardas} COPYONLY)
    endforeach()
endfunction()
