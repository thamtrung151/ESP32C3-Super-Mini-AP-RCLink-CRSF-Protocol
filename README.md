# ESP32-C3 Super Mini AP RCLink (CRSF)

Firmware biến ESP32-C3 Mini / SuperMini thành module RC Link cho Tiny Drone: phát WiFi AP `C3_RCLink`, điều khiển trực tiếp trên trình duyệt điện thoại hoặc máy tính và giao tiếp với Flight Controller (Betaflight / INAV) qua giao thức **CRSF (420000 bps)**.

## Tính năng chính
- Phát mạng WiFi mở `C3_RCLink` (`192.168.4.1`), có Captive Portal tự chuyển hướng.
- Giao diện web điều khiển Mode 2 (Throttle bên trái **không hồi tâm**, Yaw / Roll / Pitch tự hồi tâm), hiển thị `LQ`, `RSSI`, điện áp pin và Flight Mode từ FC.
- Phát CRSF `0x16` (`100 Hz`, 16 kênh 11-bit) và `0x14` (`10 Hz`, Link Statistics); giải mã telemetry `0x08` (Pin) và `0x21` (Flight Mode) từ FC.
- Khóa an toàn: chỉ cho phép `ARM` khi Throttle `<= 5%`; khi mất kết nối web quá `600 ms`, ESP32 ngừng phát CRSF để FC kích hoạt `RXLOSS` failsafe chuẩn.

## Đấu nối phần cứng

| ESP32-C3 Mini | Flight Controller | Ghi chú |
| :--- | :--- | :--- |
| `GPIO0` (TX) | `RX` (UART) | Truyền CRSF RC (`420000 bps`, 8N1) |
| `GPIO1` (RX) | `TX` (UART) | Nhận telemetry CRSF từ FC |
| `5V` | `5V` | Nguồn cấp ổn định |
| `GND` | `GND` | Chung mass |

## Ánh xạ kênh RC (`AETR1234`)

| Kênh | Chức năng | Điều khiển trên Web | Phím tắt PC |
| :--- | :--- | :--- | :--- |
| CH1 | Roll | Stick phải X | `←` / `→` |
| CH2 | Pitch | Stick phải Y | `↑` / `↓` |
| CH3 | Throttle (không lò xo) | Stick trái Y (`0–100%`) | `W` / `S` (giữ `Shift` tinh chỉnh chậm) |
| CH4 | Yaw | Stick trái X | `A` / `D` |
| CH5 (AUX 1) | ARM (Toggle 2 mức) | Nút `A` (`1000` / `2000 us`) | `1` |
| CH6 (AUX 2) | Mode (Toggle 3 mức) | Nút `B` (`1000` / `1500` / `2000 us`) | `2` |
| CH7–CH10 (AUX 3–6) | Toggle 2 mức | Nút `C`, `D`, `E`, `F` | `3`, `4`, `5`, `6` |
| CH11–CH12 (AUX 7–8) | Tuyến tính `0–100%` | 2 thanh trượt `AUX 7`, `AUX 8` | — |

Phím `Space` hoặc `X` trên máy tính dùng để cắt ga về `0%` và Disarm khẩn cấp.

## Cấu hình Betaflight
1. **Ports**: Bật `Serial Rx` trên UART nối với ESP32-C3.
2. **Receiver**: Chọn `Serial (via UART)` -> `CRSF`, bật `Telemetry`, Channel Map `AETR1234`.
3. **Modes**: Gán `ARM` vào `AUX 1` (vùng `1800–2100`), gán chế độ bay vào `AUX 2`.

## Biên dịch và nạp (PlatformIO)

```bash
pio run -e lolin_c3_mini -t upload
```

Sau khi cấp nguồn, kết nối WiFi `C3_RCLink` (không mật khẩu) và mở trình duyệt tại `http://192.168.4.1/`. Các thông số chân UART, tên WiFi, công suất phát (`WIFI_POWER_8_5dBm`) và timeout có thể chỉnh trong `include/config.h`.
