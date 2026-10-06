@echo off
setlocal

REM ============================================================
REM ATmega328P - Build and Flash
REM ============================================================

set AVRDUDE=avrdude
set HEX_FILE=build\ATmega328P.hex

echo.
echo ============================================
echo      ATmega328P BUILD AND FLASH
echo ============================================
echo.
echo [1] UNO R3 - USB Bootloader
echo [2] UNO R3 - ArduinoISP
echo [3] USBasp - ISP
echo [4] Build only
echo [0] Exit
echo.

set /p MODE="Select mode: "

if "%MODE%"=="0" exit /b 0

REM ============================================================
REM ASK COM PORT BEFORE IF BLOCK
REM ============================================================

if "%MODE%"=="1" (
    set /p COM_PORT="Enter COM port (e.g. COM3): "
)

if "%MODE%"=="2" (
    set /p COM_PORT="Enter programmer COM port (e.g. COM3): "
)

REM ============================================================
REM CONFIGURE CMAKE
REM ============================================================

echo.
echo ============================================
echo        CONFIGURING CMAKE PROJECT
echo ============================================
echo.

cmake -S . -B build -G Ninja -DCMAKE_C_COMPILER=avr-gcc

if errorlevel 1 (
    echo.
    echo [ERROR] CMake configuration failed.
    pause
    exit /b 1
)

REM ============================================================
REM BUILD
REM ============================================================

echo.
echo ============================================
echo             BUILDING PROJECT
echo ============================================
echo.

cmake --build build

if errorlevel 1 (
    echo.
    echo [ERROR] Build failed.
    pause
    exit /b 1
)

if not exist "%HEX_FILE%" (
    echo.
    echo [ERROR] HEX file not found:
    echo %HEX_FILE%
    pause
    exit /b 1
)

echo.
echo [OK] Build successful.
echo [OK] HEX file: %HEX_FILE%
echo.

REM ============================================================
REM BUILD ONLY
REM ============================================================

if "%MODE%"=="4" (
    echo [OK] Build completed.
    pause
    exit /b 0
)

REM ============================================================
REM UNO R3 - USB BOOTLOADER
REM ============================================================

if "%MODE%"=="1" (
    echo.
    echo ============================================
    echo       FLASH VIA UNO R3 BOOTLOADER
    echo ============================================
    echo.
    echo Port: %COM_PORT%
    echo Baud: 115200
    echo.

    "%AVRDUDE%" -c arduino -p m328p -P %COM_PORT% -b 115200 -U flash:w:%HEX_FILE%:i

    if errorlevel 1 (
        echo.
        echo [ERROR] Flash failed.
        pause
        exit /b 1
    )

    echo.
    echo ============================================
    echo       FLASH SUCCESSFUL
    echo ============================================
    echo.

    pause
    exit /b 0
)

REM ============================================================
REM UNO R3 - ARDUINO ISP
REM ============================================================

if "%MODE%"=="2" (
    echo.
    echo ============================================
    echo         FLASH VIA ARDUINOISP
    echo ============================================
    echo.
    echo Programmer: Arduino as ISP
    echo Port: %COM_PORT%
    echo Baud: 19200
    echo.

    "%AVRDUDE%" -c arduino -p m328p -P %COM_PORT% -b 19200 -U flash:w:%HEX_FILE%:i

    if errorlevel 1 (
        echo.
        echo [ERROR] Flash failed.
        pause
        exit /b 1
    )

    echo.
    echo [OK] Flash successful.
    echo.
    echo ============================================
    echo       SETTING CLOCK FUSE BITS
    echo ============================================
    echo.
    echo External 16 MHz crystal:
    echo CKDIV8=1, CKOUT=1, SUT=11, CKSEL=1111
    echo Low Fuse = 0xFF
    echo.

    "%AVRDUDE%" -c arduino -p m328p -P %COM_PORT% -b 19200 -U lfuse:w:0xFF:m

    if errorlevel 1 (
        echo.
        echo [ERROR] Fuse programming failed.
        pause
        exit /b 1
    )

    echo.
    echo [OK] Fuse programming successful.
    echo.

    pause
    exit /b 0
)

REM ============================================================
REM USBASP - ISP
REM ============================================================

if "%MODE%"=="3" (
    echo.
    echo ============================================
    echo          FLASH VIA USBASP ISP
    echo ============================================
    echo.
    echo Programmer: USBasp
    echo Target: ATmega328P
    echo.

    "%AVRDUDE%" -c usbasp -p m328p -U flash:w:%HEX_FILE%:i

    if errorlevel 1 (
        echo.
        echo [ERROR] Flash failed.
        pause
        exit /b 1
    )

    echo.
    echo [OK] Flash successful.
    echo.
    echo ============================================
    echo       SETTING CLOCK FUSE BITS
    echo ============================================
    echo.
    echo External 16 MHz crystal:
    echo CKDIV8=1, CKOUT=1, SUT=11, CKSEL=1111
    echo Low Fuse = 0xFF
    echo.

    "%AVRDUDE%" -c usbasp -p m328p -U lfuse:w:0xFF:m

    if errorlevel 1 (
        echo.
        echo [ERROR] Fuse programming failed.
        pause
        exit /b 1
    )

    echo.
    echo [OK] Fuse programming successful.
    echo.

    pause
    exit /b 0
)

echo.
echo [ERROR] Invalid option.
pause
exit /b 1
