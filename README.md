# BTL CO3009 – Đèn giao thông 2 tuyến trên XNUCLEO-F103RB

Hệ thống đèn giao thông ngã tư 2 tuyến (STM32F103RB), chạy hoàn toàn trên scheduler O(1).

## Tính năng
- **AUTO**: 2 tuyến Đỏ–Xanh–Vàng luân phiên theo thời gian cài đặt (mặc định R=5, G=3, A=2 giây).
- **MANUAL**: nhấn SELECT để chuyển đúng thứ tự an toàn R1-G2 → R1-A2 → G1-R2 → A1-R2.
- **TUNING**: chỉnh thời gian Đỏ/Xanh/Vàng, hiển thị trên LCD; ràng buộc `Đỏ = Xanh + Vàng`.
- **Môi trường**: DHT20 đo nhiệt độ/độ ẩm mỗi 2 s, hiển thị dòng 1 của LCD.
- **Scheduler**: `SCH_Add_Task`, `SCH_Delete_Task`, `SCH_Update` (O(1)), `SCH_Dispatch_Tasks`, hỗ trợ one-shot.

## Nút nhấn
| Nút | Chân | AUTO | MANUAL | TUNING |
|---|---|---|---|---|
| MODE | D7 (PA8) | → MANUAL | → TUNING | Nhấn: xác nhận (nếu hợp lệ) → AUTO; giữ ≥1 s: hủy → AUTO |
| SELECT | D8 (PA9) | – | trạng thái kế tiếp | chọn R → G → A |
| INC | D9 (PC7) | – | – | +1 (giữ để tăng nhanh) |
| DEC | D10 (PB6) | – | – | −1 (giữ để giảm nhanh) |

## Kết nối phần cứng
| Thiết bị | Chân Arduino | Chân STM32 |
|---|---|---|
| Đèn 1 (A, B) | D3, D4 | PB3, PB5 |
| Đèn 2 (A, B) | D5, D6 | PB4, PB10 |
| Nút MODE, SELECT | D7, D8 | PA8, PA9 |
| Nút INC, DEC | D9, D10 | PC7, PB6 |
| DHT20 + LCD | khe I2C | I2C1: PB8 (SCL), PB9 (SDA) |

## Cấu trúc mã nguồn (`TrafficLight_BTL/Core`)
| Lớp | File |
|---|---|
| Scheduler | `scheduler.c/.h` |
| Module phần cứng (duy nhất được gọi HAL, cùng `main.c`) | `software_timer`, `button`, `traffic_light`, `dht20`, `lcd` |
| Máy trạng thái (không có lệnh HAL) | `fsm_mode` (chuyển chế độ), `fsm_automatic`, `fsm_manual`, `fsm_tuning` |
| Hiển thị + dữ liệu chung | `display`, `global` |

Tick scheduler = 10 ms (TIM2, PSC=6399, ARR=99 ở 64 MHz). Các task:
`timerRun`, `button_task`, `fsm_mode_run` (10 ms) · `lcd_task` (50 ms) · `display_task` (200 ms) · `dht20_task_trigger` (2 s) · `led_heartbeat` (1 s).

## Cấu hình cần đối chiếu với phần cứng thật
- `traffic_light.h`: `TL_CODE_*` – bảng tổ hợp tín hiệu (A,B) → màu (bước 3.2).
- `button.h`: `BTN_ACTIVE_LEVEL` – mức logic khi nhấn (bước 3.3).
- `lcd.h`: `LCD_I2C_ADDR` – địa chỉ LCD từ kết quả quét I2C (bước 3.4).

## Build và nạp
1. Mở thư mục `TrafficLight_BTL` bằng STM32CubeIDE (File → Open Projects from File System).
2. Kiểm tra `SYS → Debug = Serial Wire` trong file `.ioc`.
3. Build (Ctrl+B), cắm mạch XNUCLEO-F103RB, nạp bằng Run/Debug.


