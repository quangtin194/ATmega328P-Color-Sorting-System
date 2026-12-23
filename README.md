# Hệ thống phân loại sản phẩm theo màu (ATmega328P)

Firmware bare-metal cho băng tải phân loại sản phẩm theo màu, chạy trên **ATmega328P, thạch anh 16 MHz**.

Cảm biến IR phát hiện vật, TCS34725 đọc màu, hai servo gạt vật vào khay, LCD1602 hiển thị chế độ và số lượng.

---

## 1. Sơ đồ chân

| Khối | Chân MCU | Ghi chú |
|---|---|---|
| Nút UP | PC0 | Pull-up nội, mức thấp là nhấn |
| Nút DOWN | PC1 | Pull-up nội, mức thấp là nhấn |
| Nút MODE | PD2 (INT0) | Cạnh xuống, chỉ bật khi STOP |
| Nút ENTER/STOP | PD3 (INT1) | Cạnh xuống |
| Cảm biến IR | PD7 | Mức thấp là có vật |
| Motor (PWMA, PWMB) | PD5 (OC0B) | Hai motor chung một tín hiệu PWM |
| Servo A (khay 1, xanh lá) | PB1 (OC1A) | SG90 |
| Servo B (khay 2, đỏ) | PB2 (OC1B) | SG90 |
| I2C SDA, SCL | PC4, PC5 | LCD (`0x3F`) và TCS34725 (`0x29`) |

---

## 2. Cách vận hành

Sau khi cấp nguồn, hệ thống vào chế độ **AUTO**.

| Chế độ | Màn hình | Hoạt động |
|---|---|---|
| AUTO | `AUTO` | Phát hiện vật, đọc màu, tự gạt: đỏ vào khay 2 (mở 2 s), xanh lá vào khay 1 (mở 1 s) |
| MANUAL | `MANU` | Phát hiện và đếm vật, chờ người dùng gạt bằng UP (servo A) hoặc DOWN (servo B), nhấn ENTER để xác nhận |
| STOP | `STOP` | Dừng băng tải và servo |
| Chọn chế độ | `SELE` | UP vào AUTO, DOWN vào MANUAL |

Chuyển chế độ:

```text
AUTO / MANUAL --ENTER--> STOP --MODE--> SELE --UP--> AUTO
                                             --DOWN--> MANUAL
```

Trong MANUAL, khi đang có vật chờ xử lý, lần nhấn ENTER đầu tiên là xác nhận, lần tiếp theo mới dừng.

Bố cục LCD:

```text
AUTO      T:00
R:00 G:00 A:00
```

`T` là tổng, `R` đỏ, `G` xanh lá, `A` màu khác. Mỗi bộ đếm dừng ở 99.

---

## 3. Cấu hình

| Thông số | File | Mặc định |
|---|---|---|
| `OPEN_ANGLE`, `CLOSE_ANGLE` | `inc/app/sorting_app.h` | 90, 0 |
| `TIMEOUT_AUTO_A`, `TIMEOUT_AUTO_B` | `inc/app/sorting_app.h` | 1000, 2000 (ms) |
| `IR_TO_COLOR_MS` | `inc/app/sorting_app.h` | 250 (ms) |
| `MOTOR_SPEED` (0 đến 255) | `inc/app/sorting_app.h` | 128 |
| `MAX_COUNT` (tối đa 99 do LCD) | `inc/app/sorting_app.h` | 99 |
| `BLACK_R`, `BLACK_G`, `BLACK_B` | `inc/driver/color_sensor.h` | 0 (chưa hiệu chuẩn) |
| `WHITE_R`, `WHITE_G`, `WHITE_B` | `inc/driver/color_sensor.h` | 1000 (chưa hiệu chuẩn) |
| `RED_R_MIN`, `GREEN_G_MIN`, `LOW_MAX` | `inc/driver/color_sensor.h` | 180, 140, 80 |
| `CLEAR_MIN` | `inc/driver/color_sensor.h` | 100 |
| `LCD_I2C_ADDRESS` | `inc/driver/lcd.h` | `0x3F` (PCF8574AT), `0x27` nếu là PCF8574T |

### Hiệu chuẩn cảm biến màu

Đo trên mô hình đã lắp xong, giữ nguyên khoảng cách và hộp che:

1. Đặt giấy trắng dưới cảm biến, đọc R, G, B bằng `ColorSensor_read()`, ghi vào `WHITE_R`, `WHITE_G`, `WHITE_B`.
2. Đặt giấy đen mờ, đọc tương tự, ghi vào `BLACK_R`, `BLACK_G`, `BLACK_B`.
3. Build và nạp lại.

Giá trị mỗi kênh được quy đổi: `(thô - BLACK) * 255 / (WHITE - BLACK)`.

- Đỏ: R >= 180, G và B <= 80.
- Xanh lá: G >= 140, R và B <= 80.
- Còn lại: màu khác.

---

## 4. Môi trường phát triển

| Công cụ | Mục đích |
|---|---|
| AVR-GCC, AVR Binutils | Biên dịch, tạo file HEX, xem dung lượng |
| CMake, Ninja | Cấu hình và build |
| AVRDUDE | Nạp firmware |
| VS Code | Soạn code (khuyến nghị, không bắt buộc) |

Kiểm tra đã cài đủ:

```powershell
avr-gcc --version
avr-objcopy --version
avr-size --version
cmake --version
ninja --version
avrdude --version
```

---

## 5. Build và nạp

Chạy tại thư mục gốc của project.

Windows:

```powershell
.\build_and_flash.bat
```

Linux, macOS:

```bash
./build_and_flash.sh
```

Các lựa chọn của `build_and_flash.bat`:

```text
[1] UNO R3 - USB Bootloader
[2] UNO R3 - ArduinoISP
[3] USBasp - ISP
[4] Build only
[0] Exit
```

File firmware tạo ra: `build/ATmega328P.hex`.

Lựa chọn 2 và 3 ghi thêm low fuse `0xFF` (thạch anh ngoài 16 MHz) sau khi nạp. Chỉ dùng khi mạch đã gắn thạch anh, nếu không chip sẽ không phản hồi.

---

## 6. Cấu trúc project

```text
├── CMakeLists.txt
├── build_and_flash.bat
├── build_and_flash.sh
├── README.md
├── inc/
│   ├── app/
│   ├── driver/
│   └── hal/
└── src/
    ├── main.c
    ├── app/
    ├── driver/
    └── hal/
```

| Tầng | Vai trò |
|---|---|
| `app/` | Máy trạng thái và logic phân loại |
| `driver/` | Nút nhấn, cảm biến màu, IR, LCD, motor, servo |
| `hal/` | GPIO, ngắt ngoài, timer, I2C, UART, macro thao tác bit |

```text
Application -> Driver -> HAL -> ATmega328P
```

Thư mục `build/` được tạo tự động, không commit lên Git.

---

## 7. Giới hạn đã biết

- Khi servo đang gạt, IR không được đọc. Các vật cần cách nhau tối thiểu 20 cm với băng tải không quá 5 cm/s.
- Cảm biến hoặc LCD mất kết nối thì không có thông báo lỗi.
