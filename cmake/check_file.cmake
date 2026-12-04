# Tikrina, ar FILE yra kiekvienas REQUIRE tekstas ir nėra nė vieno FORBID.
# Checks that FILE contains every REQUIRE text and none of the FORBID texts.
#   cmake -DNAME=... -DFILE=... -DREQUIRE=a|b -DFORBID=c|d -P check_file.cmake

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
if(NOT EXISTS ${FILE})
    kursas_fail("\n=== ${NAME}: NEPAVYKO / FAILED ===\n"
        "Nėra failo / File missing: ${FILE}\n")
endif()
file(READ ${FILE} text)

set(problem "")
string(REPLACE "|" ";" require "${REQUIRE}")
foreach(want IN LISTS require)
    string(FIND "${text}" "${want}" at)
    if(at EQUAL -1)
        string(APPEND problem "  trūksta / missing: ${want}\n")
    endif()
endforeach()
string(REPLACE "|" ";" forbid "${FORBID}")
foreach(bad IN LISTS forbid)
    string(FIND "${text}" "${bad}" at)
    if(NOT at EQUAL -1)
        string(APPEND problem "  dar liko / still there: ${bad}\n")
    endif()
endforeach()

if(NOT problem STREQUAL "")
    kursas_fail("\n=== ${NAME}: NEPAVYKO / FAILED ===\n"
        "Failas / File: ${FILE}\n${problem}")
endif()
