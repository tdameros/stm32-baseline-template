cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME stm32-baseline-template)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
    bsp_nucleo_f401re.c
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

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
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

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
    # LOG_LEVEL gates LOG_ERROR/WARN/INFO/DEBUG at compile time (see src/log/log.h).
    $<$<CONFIG:Debug>:LOG_LEVEL=LOG_LEVEL_DEBUG>
    $<$<CONFIG:Release>:LOG_LEVEL=LOG_LEVEL_WARN>
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)
