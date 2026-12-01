# ATmega328P Color Sorting System

Bare-metal embedded system for automatic color-based product sorting using **ATmega328P**.

---

## Development Environment

| Tool | Purpose | Required |
|---|---|:---:|
| **AVR-GCC** | Compile C code for ATmega328P | Yes |
| **AVR Binutils** | Generate HEX and check memory usage | Yes |
| **CMake** | Configure the build system | Yes |
| **Ninja** | Execute the build | Yes |
| **AVRDUDE** | Flash firmware to the MCU | Yes |
| **VS Code** | Code editor | Recommended |

---
## 0. Install tool for WSL
```powershell
sudo apt update
```

```powershell
sudo apt install -y \
    gcc-avr \
    avr-libc \
    binutils-avr \
    cmake \
    ninja-build \
    avrdude \
    git \
    build-essential

```
---
## 1. Check Development Environment

Open **PowerShell** and run the following commands.

### AVR-GCC

```powershell
avr-gcc --version
```

Also check the required AVR utilities:

```powershell
avr-objcopy --version
avr-size --version
```

If the commands return version information, the AVR toolchain is available.

### CMake

```powershell
cmake --version
```

### Ninja

```powershell
ninja --version
```

### AVRDUDE

```powershell
avrdude --version
```

### VS Code

```powershell
code --version
```

> VS Code is recommended for development but is not required by the build system.

---

## 2. Check All Tools

The following commands can be used to check the entire development environment at once:

```powershell
avr-gcc --version
avr-objcopy --version
avr-size --version
cmake --version
ninja --version
avrdude --version
code --version
```

If all commands return version information, the development environment is ready.

---

## 3. Build & Flash

From the project root:

```powershell
.\build_and_flash.bat
```
If using WSL
```
./build_and_flash.sh
```

The script provides the following options:

```text
[1] UNO R3 - USB Bootloader
[2] UNO R3 - ArduinoISP
[3] USBasp - ISP
[4] Build only
[0] Exit
```

### Build only

Select:

```text
4
```

The generated firmware will be:

```text
build/ATmega328P.hex
```

---

## 4. Project Structure

```text
ATmega328P-Color-Sorting-System/
│
├── CMakeLists.txt
├── build_and_flash.bat
├── README.md
│
├── inc/
│   ├── hal/
│   └── drivers/
│
├── src/
│   ├── main.c
│   ├── hal/
│   └── drivers/
│
└── docs/
```

### Directory Overview

| Directory | Description |
|---|---|
| `src/` | Source code |
| `inc/` | Header files |
| `src/hal/` | Hardware Abstraction Layer |
| `inc/hal/` | HAL header files |
| `src/drivers/` | Hardware module drivers |
| `inc/drivers/` | Driver header files |
| `build/` | Generated build files and firmware |

> The `build/` directory is generated automatically and should not be committed to Git.

---

## 5. Development Approach

The firmware is developed using a **bare-metal architecture**.

```text
Application
     │
     ▼
 Device Drivers
     │
     ▼
    HAL
     │
     ▼
ATmega328P Hardware
```

