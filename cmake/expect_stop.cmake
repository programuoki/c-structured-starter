# Paleidžia PROGRAM, kuri SAVO funkciją kviečia su netinkamais duomenimis.
# Testas praeina tik tada, kai programa sustoja su klaida (pvz. assert).
# Runs PROGRAM, which calls a function with invalid data. The test passes
# only when the program stops with an error (e.g. an assert).
#   cmake -DNAME=... -DPROGRAM=... -DMESSAGE=... -P expect_stop.cmake

cmake_minimum_required(VERSION 3.21)

# Atspausdina ataskaitą tokią, kokia ji yra, ir baigia testą nesėkme.
# Prints the report as it is and fails the test.
function(kursas_fail)
    if(ARGC EQUAL 1)
        set(text "${ARGV0}")
    else()
        string(CONCAT text ${ARGN})
    endif()
    message(NOTICE "${text}")
    message(FATAL_ERROR "${NAME}: NEPAVYKO / FAILED")
endfunction()

if(NOT EXISTS ${PROGRAM})
    kursas_fail("\n=== ${NAME}: NEPAVYKO / FAILED ===\n"
        "Programa nesukompiliuota: pirma pataisyk kompiliavimo klaidas.\n"
        "The program was not built: fix the compile errors first.\n"
        "  ${PROGRAM}\n")
endif()
execute_process(COMMAND ${PROGRAM}
                OUTPUT_VARIABLE out
                ERROR_VARIABLE err
                RESULT_VARIABLE code
                ENCODING UTF8
                TIMEOUT 5)
if("${code}" STREQUAL "0")
    kursas_fail("\n=== ${NAME}: NEPAVYKO / FAILED ===\n"
        "Programa nesustojo, nors turėjo. / The program did not stop, but it should have.\n"
        "${MESSAGE}\n"
        "--- išvestis / output ---\n${out}")
endif()
