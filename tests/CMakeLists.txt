cmake_minimum_required(VERSION 3.22)

# Native unit tests for portable src/ modules -- built with the host
# compiler and run on the host, not the target MCU. A module that touches
# bsp.h gets a minimal test-only stub instead of a real board (bsp_stub.c),
# so tests need neither hardware nor a board's CMake project. utest.h
# (lib/utest) supplies the test runner/assertions.

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

project(stm32-baseline-template-tests C)

add_executable(tests
    bsp_stub.c
    test_button.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/button/button.c
)

target_include_directories(tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/button
    ${CMAKE_CURRENT_SOURCE_DIR}/../lib/utest/include
)

enable_testing()
add_test(NAME tests COMMAND tests)
