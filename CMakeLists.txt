# Struktūrinis programavimas (C) – kurso repozitorija.
# Šito failo keisti nereikia: kiekviena tema prideda savo aplanką
# praktika/NN arba nd/NN su savo CMakeLists.txt, o šis failas juos
# randa pats.
#
# Structured Programming (C) – the course repository.
# You don't need to change this file: every topic adds its own folder
# praktika/NN or nd/NN with its own CMakeLists.txt, and this file finds
# them by itself.

cmake_minimum_required(VERSION 3.21)
project(kursas LANGUAGES C)

# Grynas C17: be GNU plėtinių. / Pure C17: no GNU extensions.
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Kiekvienas įspėjimas yra klaida. / Every warning is an error.
add_compile_options(-Wall -Wextra -Werror -pedantic -Wvla)

# AddressSanitizer + UndefinedBehaviorSanitizer. MinGW (CLion Windows'e)
# jų neturi, todėl jie įjungiami tik GitHub CI (preset "ci", Linux).
# MinGW (CLion on Windows) has no sanitizers, so they are on only in
# GitHub CI (the "ci" preset, Linux).
option(KURSAS_SANITIZE "Build with ASan + UBSan" OFF)
if(KURSAS_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all
                        -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address,undefined)
endif()

enable_testing()
include(cmake/KursasTests.cmake)

# input.h: read_int, read_double, read_line (nuo 2 temos / from topic 2).
add_library(kursas_input STATIC src/input.c)
target_include_directories(kursas_input PUBLIC include)

add_subdirectory(tests)

# Kiekvienas praktika/NN, nd/NN ir kontrolinis/N aplankas su CMakeLists.txt.
# Every praktika/NN, nd/NN and kontrolinis/N folder that has a CMakeLists.txt.
file(GLOB kursas_dirs CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/praktika/*/CMakeLists.txt
     ${CMAKE_CURRENT_SOURCE_DIR}/nd/*/CMakeLists.txt
     ${CMAKE_CURRENT_SOURCE_DIR}/kontrolinis/*/CMakeLists.txt)
list(SORT kursas_dirs)
foreach(lists ${kursas_dirs})
    get_filename_component(dir ${lists} DIRECTORY)
    add_subdirectory(${dir})
endforeach()
