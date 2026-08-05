cmake_minimum_required(VERSION 3.22)

# "Board" with no MCU and no CubeMX export -- see bsp_linux_host.c. Compiled
# with the host's native compiler, not arm-none-eabi-gcc.

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

set(CMAKE_PROJECT_NAME stm32-baseline-template)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

project(${CMAKE_PROJECT_NAME} C)

find_package(Threads REQUIRED)

# LOG_LEVEL gates LOG_ERROR/WARN/INFO/DEBUG at compile time (see src/log/log.h).
add_compile_definitions(
    $<$<CONFIG:Debug>:LOG_LEVEL=LOG_LEVEL_DEBUG>
    $<$<CONFIG:Release>:LOG_LEVEL=LOG_LEVEL_WARN>
)

add_executable(${CMAKE_PROJECT_NAME}
    main.c
    bsp_linux_host.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/app/app.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/power/low_power.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/uart/uart_nonblocking.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/log/log.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/shell/shell.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/shell/shell_commands.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/button/button.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/drivers/eeprom/eeprom.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/drivers/temperature_sensor/temperature_sensor.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/lwrb/src/lwrb.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/lwprintf/src/lwprintf.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/microrl/src/microrl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/microsh/src/microsh.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/sha256/src/sha256.c
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/app
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/power
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/uart
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/log
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/shell
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/button
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/drivers/eeprom
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src/drivers/temperature_sensor
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/log/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/lwrb/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/lwprintf/include
    # microrl/microsh use unqualified #include "microrl.h"/"microsh.h" internally
    # (unlike lwrb/lwprintf), so their include path must point at the leaf folder
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/microrl/include/microrl
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/microsh/include/microsh
    ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/sha256/include
)

target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE Threads::Threads)
