cmake_minimum_required(VERSION 3.20)

# ============================================================
# AVR Cross Compilation
# ============================================================

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR avr)

# Do not try to link/run a native Windows executable
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# ============================================================
# Project
# ============================================================

project(ATmega328P C)

# ============================================================
# AVR Toolchain
# ============================================================

set(CMAKE_C_COMPILER avr-gcc)
set(CMAKE_OBJCOPY avr-objcopy)
set(CMAKE_SIZE avr-size)

# ============================================================
# MCU Configuration
# ============================================================

set(MCU atmega328p)
set(F_CPU 16000000UL)

# ============================================================
# Source Files
# ============================================================

add_executable(${PROJECT_NAME}.elf
    src/main.c
    src/app/sorting_app.c
    src/hal/i2c.c
    src/hal/uart.c
    src/hal/gpio.c
    src/hal/timer.c
    src/driver/button.c
    src/driver/servo.c
    src/driver/mortor.c
    src/driver/ir_sensor.c
    src/driver/color_sensor.c
    src/driver/lcd.c
)
target_include_directories(ATmega328P.elf PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)
# ============================================================
# Compiler Options
# ============================================================

target_compile_options(${PROJECT_NAME}.elf PRIVATE
    -mmcu=${MCU}
    -Os
    -Wall
    -Wextra
    -DF_CPU=${F_CPU}
)

# ============================================================
# Linker Options
# ============================================================

target_link_options(${PROJECT_NAME}.elf PRIVATE
    -mmcu=${MCU}
)

# ============================================================
# Generate HEX + Show Memory Usage
# ============================================================

add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD

    COMMAND ${CMAKE_OBJCOPY}
        -O ihex
        -R .eeprom
        $<TARGET_FILE:${PROJECT_NAME}.elf>
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.hex

    COMMAND ${CMAKE_SIZE}
        $<TARGET_FILE:${PROJECT_NAME}.elf>
)
