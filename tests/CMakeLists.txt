# input.h testai: ar pagalbinė biblioteka elgiasi taip, kaip aprašyta.
# Tests of input.h: does the helper library behave as documented.
add_executable(input_demo input_demo.c)
target_link_libraries(input_demo PRIVATE kursas_input)
kursas_output_test(NAME kursas_input
                   TARGET input_demo
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/input_demo.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/input_demo.expected.txt
                   LABEL kursas)
