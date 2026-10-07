#!/usr/bin/env bash

set -u

# ============================================================
# ATmega328P - Build and Flash
# ============================================================

AVRDUDE="avrdude"
HEX_FILE="build/ATmega328P.hex"

echo
echo "============================================"
echo "     ATmega328P BUILD AND FLASH"
echo "============================================"
echo
echo "[1] UNO R3 - USB Bootloader"
echo "[2] UNO R3 - ArduinoISP"
echo "[3] USBasp - ISP"
echo "[4] Build only"
echo "[0] Exit"
echo

read -r -p "Select mode: " MODE

if [[ "$MODE" == "0" ]]; then
    exit 0
fi

# ============================================================
# ASK SERIAL PORT
# ============================================================

COM_PORT=""

if [[ "$MODE" == "1" ]]; then
    read -r -p "Enter serial port (e.g. /dev/ttyACM0): " COM_PORT
fi

if [[ "$MODE" == "2" ]]; then
    read -r -p "Enter programmer serial port (e.g. /dev/ttyACM0): " COM_PORT
fi

# ============================================================
# CONFIGURE CMAKE
# ============================================================

echo
echo "============================================"
echo "       CONFIGURING CMAKE PROJECT"
echo "============================================"
echo

cmake -S . -B build -G Ninja -DCMAKE_C_COMPILER=avr-gcc

if [[ $? -ne 0 ]]; then
    echo
    echo "[ERROR] CMake configuration failed."
    read -r -p "Press Enter to continue..."
    exit 1
fi

# ============================================================
# BUILD
# ============================================================

echo
echo "============================================"
echo "            BUILDING PROJECT"
echo "============================================"
echo

cmake --build build

if [[ $? -ne 0 ]]; then
    echo
    echo "[ERROR] Build failed."
    read -r -p "Press Enter to continue..."
    exit 1
fi

if [[ ! -f "$HEX_FILE" ]]; then
    echo
    echo "[ERROR] HEX file not found:"
    echo "$HEX_FILE"
    read -r -p "Press Enter to continue..."
    exit 1
fi

echo
echo "[OK] Build successful."
echo "[OK] HEX file: $HEX_FILE"
echo

# ============================================================
# BUILD ONLY
# ============================================================

if [[ "$MODE" == "4" ]]; then
    echo "[OK] Build completed."
    read -r -p "Press Enter to continue..."
    exit 0
fi

# ============================================================
# UNO R3 - USB BOOTLOADER
# ============================================================

if [[ "$MODE" == "1" ]]; then
    echo
    echo "============================================"
    echo "      FLASH VIA UNO R3 BOOTLOADER"
    echo "============================================"
    echo
    echo "Port: $COM_PORT"
    echo "Baud: 115200"
    echo

    "$AVRDUDE" \
        -c arduino \
        -p m328p \
        -P "$COM_PORT" \
        -b 115200 \
        -U "flash:w:$HEX_FILE:i"

    if [[ $? -ne 0 ]]; then
        echo
        echo "[ERROR] Flash failed."
        read -r -p "Press Enter to continue..."
        exit 1
    fi

    echo
    echo "============================================"
    echo "          FLASH SUCCESSFUL"
    echo "============================================"
    echo

    read -r -p "Press Enter to continue..."
    exit 0
fi

# ============================================================
# UNO R3 - ARDUINO ISP
# ============================================================

if [[ "$MODE" == "2" ]]; then
    echo
    echo "============================================"
    echo "        FLASH VIA ARDUINOISP"
    echo "============================================"
    echo
    echo "Programmer: Arduino as ISP"
    echo "Port: $COM_PORT"
    echo "Baud: 19200"
    echo

    "$AVRDUDE" \
        -c arduino \
        -p m328p \
        -P "$COM_PORT" \
        -b 19200 \
        -U "flash:w:$HEX_FILE:i"

    if [[ $? -ne 0 ]]; then
        echo
        echo "[ERROR] Flash failed."
        read -r -p "Press Enter to continue..."
        exit 1
    fi

    echo
    echo "[OK] Flash successful."
    echo
    echo "============================================"
    echo "       SETTING CLOCK FUSE BITS"
    echo "============================================"
    echo
    echo "External 16 MHz crystal:"
    echo "CKDIV8=1, CKOUT=1, SUT=11, CKSEL=1111"
    echo "Low Fuse = 0xFF"
    echo

    "$AVRDUDE" \
        -c arduino \
        -p m328p \
        -P "$COM_PORT" \
        -b 19200 \
        -U "lfuse:w:0xFF:m"

    if [[ $? -ne 0 ]]; then
        echo
        echo "[ERROR] Fuse programming failed."
        read -r -p "Press Enter to continue..."
        exit 1
    fi

    echo
    echo "[OK] Fuse programming successful."
    echo

    read -r -p "Press Enter to continue..."
    exit 0
fi

# ============================================================
# USBASP - ISP
# ============================================================

if [[ "$MODE" == "3" ]]; then
    echo
    echo "============================================"
    echo "         FLASH VIA USBASP ISP"
    echo "============================================"
    echo
    echo "Programmer: USBasp"
    echo "Target: ATmega328P"
    echo

    "$AVRDUDE" \
        -c usbasp \
        -p m328p \
        -U "flash:w:$HEX_FILE:i"

    if [[ $? -ne 0 ]]; then
        echo
        echo "[ERROR] Flash failed."
        read -r -p "Press Enter to continue..."
        exit 1
    fi

    echo
    echo "[OK] Flash successful."
    echo
    echo "============================================"
    echo "       SETTING CLOCK FUSE BITS"
    echo "============================================"
    echo
    echo "External 16 MHz crystal:"
    echo "CKDIV8=1, CKOUT=1, SUT=11, CKSEL=1111"
    echo "Low Fuse = 0xFF"
    echo

    "$AVRDUDE" \
        -c usbasp \
        -p m328p \
        -U "lfuse:w:0xFF:m"

    if [[ $? -ne 0 ]]; then
        echo
        echo "[ERROR] Fuse programming failed."
        read -r -p "Press Enter to continue..."
        exit 1
    fi

    echo
    echo "[OK] Fuse programming successful."
    echo

    read -r -p "Press Enter to continue..."
    exit 0
fi

# ============================================================
# INVALID OPTION
# ============================================================

echo
echo "[ERROR] Invalid option."
read -r -p "Press Enter to continue..."
exit 1