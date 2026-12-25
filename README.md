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
| Motor (PWMA, PWMB) | PD5 (OC0B) | Mạch có 2 ngõ ra chung tín hiệu PWM, băng tải chỉ dùng 1 motor DC |
| Servo A (khay 1, xanh lá) | PB1 (OC1A) | SG90 |
| Servo B (khay 2, đỏ) | PB2 (OC1B) | SG90 |
| I2C SDA, SCL | PC4, PC5 | LCD (`0x27`) và TCS34725 (`0x29`) |

---

## 2. Cách vận hành

Sau khi cấp nguồn, hệ thống vào chế độ **AUTO**.

| Chế độ | Màn hình | Hoạt động |
|---|---|---|
| AUTO | `AUTO` | Phát hiện vật, dừng băng tải 1 s để đọc màu, chạy tiếp và tự gạt: đỏ vào khay 2 (mở 3 s), xanh lá vào khay 1 (mở 2 s), màu khác đi thẳng |
| MANUAL | `MANU` | Phát hiện vật, đọc màu và đếm, rồi chờ người dùng: UP mở/đóng servo A, DOWN mở/đóng servo B, ENTER xác nhận (servo tự đóng) |
| STOP | `STOP` | Dừng băng tải, đưa servo về vị trí đóng rồi tắt PWM |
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
| `OPEN_ANGLE`, `CLOSE_ANGLE` | `inc/app/sorting_app.h` | 45, 0 |
| `TIMEOUT_AUTO_A`, `TIMEOUT_AUTO_B` | `inc/app/sorting_app.h` | 2000 (xanh lá), 3000 (đỏ) (ms) |
| `IR_TO_COLOR_MS` | `inc/app/sorting_app.h` | 1000 (ms) |
| `MOTOR_SPEED` (0 đến 255) | `inc/app/sorting_app.h` | 25 |
| `SERVO_RETURN_MS` | `inc/app/sorting_app.h` | 500 (ms) |
| `MAX_COUNT` (tối đa 99 do LCD) | `inc/app/sorting_app.h` | 99 |
| `BLACK_R`, `BLACK_G`, `BLACK_B` | `inc/driver/color_sensor.h` | 155, 243, 200 |
| `WHITE_R`, `WHITE_G`, `WHITE_B` | `inc/driver/color_sensor.h` | 1682, 2391, 2151 |
| `RED_R_MIN`, `GREEN_G_MIN` | `inc/driver/color_sensor.h` | 59, 22 |
| `LOW_R_MAX`, `LOW_G_MAX`, `LOW_B_MAX` | `inc/driver/color_sensor.h` | 40, 18, 25 |
| `CLEAR_MIN` | `inc/driver/color_sensor.h` | 100 |
| `LCD_I2C_ADDRESS` | `inc/driver/lcd.h` | `0x27` (PCF8574T), `0x3F` nếu là PCF8574AT |

### Hiệu chuẩn cảm biến màu

Các giá trị trên phụ thuộc vào khoảng cách và ánh sáng lúc đo. Khi thay đổi mô hình, đo lại với đúng khoảng cách và hộp che sẽ dùng:

1. Đặt giấy trắng dưới cảm biến, đọc R, G, B bằng `ColorSensor_read()` (ví dụ hiển thị tạm lên LCD), ghi vào `WHITE_R`, `WHITE_G`, `WHITE_B`.
2. Đặt giấy đen mờ, đọc tương tự, ghi vào `BLACK_R`, `BLACK_G`, `BLACK_B`.
3. Chỉnh lại ngưỡng màu nếu cần, build và nạp lại.

Giá trị mỗi kênh được quy đổi: `(thô - BLACK) * 255 / (WHITE - BLACK)`.

- Đỏ: R >= 59, G <= 18, B <= 25.
- Xanh lá: R <= 40, G >= 22, B <= 25.
- Còn lại, hoặc kênh Clear (thô) < `CLEAR_MIN` = 100: màu khác.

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

Nạp qua UART dùng lựa chọn 1 (giao thức `arduino`, 115200 baud), yêu cầu chip đã có bootloader tương thích. Firmware không dùng UART khi chạy.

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
| `hal/` | GPIO, ngắt ngoài, timer, I2C, macro thao tác bit |

```text
Application -> Driver -> HAL -> ATmega328P
```

Thư mục `build/` được tạo tự động, không commit lên Git.

---

## 7. Giới hạn đã biết

- Khi servo đang gạt (AUTO), IR không được đọc trong khi băng tải vẫn chạy tối đa 3 s. Khoảng cách giữa hai vật phải lớn hơn vận tốc băng tải × 3 s (ví dụ 5 cm/s thì hơn 15 cm). Đây là giá trị tính từ code, chưa đo trên mô hình.
- Trong MANUAL, vật tiếp theo không được nhận cho đến khi vật hiện tại được xác nhận bằng ENTER.
- Cảm biến hoặc LCD mất kết nối thì không có thông báo lỗi.
