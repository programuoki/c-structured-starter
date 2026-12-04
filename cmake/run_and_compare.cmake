# Paleidžia PROGRAM su INPUT įvestimi ir lygina išvestį su EXPECTED.
# Runs PROGRAM with INPUT as its input and compares the output with EXPECTED.
#   cmake -DNAME=... -DPROGRAM=... -DEXPECTED=... -DINPUT=... [-DMESSAGE=...] -P run_and_compare.cmake
#
# Neigiamas atsakymas visada pasako, KUR skirtumas: pirmą nesutampančią
# eilutę, su matomais tarpais ir tabuliacijomis.
# A failure always says WHERE: the first line that differs, with spaces and
# tabs made visible.

cmake_minimum_required(VERSION 3.21)

# Atspausdina ataskaitą tokią, kokia ji yra, ir baigia testą nesėkme.
# message(FATAL_ERROR) perlaužytų eilutes ir suspaustų tarpus.
# Prints the report as it is and fails the test. message(FATAL_ERROR)
# would re-wrap the lines and squeeze the spaces.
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
# input.h parodo įvestas eilutes, todėl išvestis atrodo kaip konsolėje.
# input.h shows the lines it reads, so the output looks like the console.
set(ENV{KURSAS_ECHO} 1)
execute_process(COMMAND ${PROGRAM}
                INPUT_FILE ${INPUT}
                OUTPUT_VARIABLE actual
                ERROR_VARIABLE errors
                RESULT_VARIABLE code
                ENCODING UTF8
                TIMEOUT 5)
file(READ ${EXPECTED} expected)

# Windows rašo \r\n, Linux \n: lyginam be \r. / Compare without \r.
string(REPLACE "\r\n" "\n" actual "${actual}")
string(REPLACE "\r\n" "\n" expected "${expected}")

# Matomi tarpai: tab -> \t, tarpas eilutės gale -> ·.
# Visible whitespace: tab -> \t, a space at the end of a line -> ·.
# Paduodamas kintamojo VARDAS, kad ; eilutėje nesuskaidytų argumento.
# Pass the variable NAME so a ; in the line doesn't split the argument.
function(visible in_var out)
    set(text "${${in_var}}")
    string(REPLACE "\t" "\\t" text "${text}")
    if(text MATCHES "^(.*[^ ])?( +)$")
        string(LENGTH "${CMAKE_MATCH_2}" n)
        string(REPEAT "·" ${n} dots)
        set(text "${CMAKE_MATCH_1}${dots}")
    endif()
    set(${out} "${text}" PARENT_SCOPE)
endfunction()

# Ima pirmą eilutę iš teksto. / Takes the first line off a text.
function(next_line text_var line_var has_var)
    set(text "${${text_var}}")
    if(text STREQUAL "")
        set(${has_var} FALSE PARENT_SCOPE)
        set(${line_var} "" PARENT_SCOPE)
        return()
    endif()
    string(FIND "${text}" "\n" nl)
    if(nl EQUAL -1)
        set(${line_var} "${text}" PARENT_SCOPE)
        set(${text_var} "" PARENT_SCOPE)
    else()
        string(SUBSTRING "${text}" 0 ${nl} line)
        math(EXPR rest "${nl} + 1")
        string(SUBSTRING "${text}" ${rest} -1 text)
        set(${line_var} "${line}" PARENT_SCOPE)
        set(${text_var} "${text}" PARENT_SCOPE)
    endif()
    set(${has_var} TRUE PARENT_SCOPE)
endfunction()

set(problem "")
if(NOT code EQUAL 0)
    set(problem "Programa baigėsi su kodu ${code} (turi būti 0).\nThe program ended with code ${code} (must be 0).\n")
endif()

if(NOT actual STREQUAL expected)
    set(a "${actual}")
    set(e "${expected}")
    set(line_no 0)
    while(TRUE)
        math(EXPR line_no "${line_no} + 1")
        next_line(e e_line e_has)
        next_line(a a_line a_has)
        if(NOT e_has AND NOT a_has)
            # Skiriasi tik paskutinis \n. / Only the final \n differs.
            break()
        endif()
        if(NOT e_has OR NOT a_has OR NOT e_line STREQUAL a_line)
            break()
        endif()
    endwhile()
    if(e_has)
        visible(e_line e_show)
        set(e_show "|${e_show}|")
    else()
        set(e_show "(išvestis turi baigtis / the output should end here)")
    endif()
    if(a_has)
        visible(a_line a_show)
        set(a_show "|${a_show}|")
    else()
        set(a_show "(išvestis baigėsi / the output ended)")
    endif()
    if(NOT e_has AND NOT a_has)
        string(APPEND problem
            "Išvestis skiriasi tik pabaiga: patikrink paskutinį \\n.\n"
            "The output differs only at the end: check the last \\n.\n")
    else()
        string(APPEND problem
            "Išvestis nesutampa ${line_no} eilutėje. / The output differs on line ${line_no}.\n"
            "  laukta / expected: ${e_show}\n"
            "  gauta  / got:      ${a_show}\n"
            "  (\\t = tabuliacija / tab, · = tarpas gale / trailing space)\n")
    endif()
endif()

if(problem STREQUAL "")
    return()
endif()

set(report "\n=== ${NAME}: NEPAVYKO / FAILED ===\n${problem}")
if(DEFINED MESSAGE AND NOT MESSAGE STREQUAL "")
    string(APPEND report "\n${MESSAGE}\n")
endif()
if(NOT errors STREQUAL "")
    string(APPEND report "\n--- klaidų išvestis / error output (stderr) ---\n${errors}\n")
endif()
string(APPEND report "\n--- visa gauta išvestis / full output ---\n${actual}\n--- pabaiga / end ---\n")
kursas_fail("${report}")
