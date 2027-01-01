# DevEBox STM32H743VIT6 — PX4 board port

Board port cho module **MCUDev DevEBox STM32H7XX_M** (STM32H743VIT6, LQFP100) cắm trên
mạch đế quadcopter tự thiết kế. Bắt nguồn từ `boards/matek/h743` (PX4 v1.18.0, cùng chip).
Bảng gán chân: `hardware/01_fc_carrier/PINOUT.md` trong repo `quadcopter_prj`.

```bash
make devebox_h743_bootloader   # -> build/devebox_h743_bootloader/devebox_h743_bootloader.bin
make devebox_h743_default      # -> build/devebox_h743_default/devebox_h743_default.px4
```

Bản bootloader đã build sẵn: `extras/devebox_h743_bootloader.bin` (nạp vào 0x08000000 bằng
ST-Link/SWD hoặc USB DFU).

## Khác với Matek H743

| Mục | DevEBox H743 |
|---|---|
| Thạch anh HSE | **25 MHz** (Matek 8 MHz). PLL1 = 25/5×192 = 960 MHz → SYSCLK 480 MHz; PLL2 = 100 MHz (SPI, ADC); PLL3Q = 48 MHz (USB). Bootloader `OSC_FREQ 25` |
| Board ID | **57000** (riêng, chưa đăng ký) để không nạp nhầm firmware Matek (1013) |
| IMU | ICM-20948 trên SPI1 (PA5/PA6/**PA7**), CS PA4, DRDY PC4. Không bật la bàn AK09916 trong chip |
| Baro | BMP280 trên I2C2 nội (PB10/PB11), địa chỉ 0x76 |
| La bàn | HMC5883L/QMC5883L trên I2C1 ngoài, chuyển sang **PB8/PB9** (PB6 dùng cho QSPI flash), tự dò bởi `rc.sensors` |
| SPI4 ngoài | Chừa cho optical flow, CS PE11 (`COMMON_OPTICAL_FLOW` đã bật) |
| ESC | 4 kênh TIM5 CH1–4 (PA0–PA3), mặc định DShot300. Theo PCB `02_fc_board_1layer`: PA0 = FR, PA1 = FL, PA2 = RR, PA3 = RL, nên `PWM_MAIN_FUNC1..4` = Motor 1, 3, 4, 2 (`init/rc.board_defaults`) |
| ADC | Chỉ PC0 (điện áp pin) và PC1 (dòng). PCB hiện tại chưa nối hai chân này nên `BAT1_SOURCE` mặc định là -1 (tắt) |
| SRF05 | TRIG PE5, ECHO PE6 (`GPIO_ULTRASOUND_*`), bật bằng `SENS_EN_SR05` |
| USB VBUS | DevEBox không có chân cảm biến VBUS: `BOARD_USB_VBUS_SENSE_DISABLED`, VBUS giả trên PE3 (nút K1) kéo lên |
| LED | Không có LED trạng thái (LED D2 trên PA1 trùng ESC M2) |
| Lưu tham số | Trên thẻ microSD (`/fs/microsd/params`), board không có FRAM. Bắt buộc gắn thẻ, nếu không mọi cấu hình mất khi khởi động lại |
| Bỏ | SPI2 (OSD), SPI3, CAN/UAVCAN, tone alarm, TIM3/TIM4/TIM15, các IMU/baro của Matek |

## Cổng serial

| Thiết bị | UART | Chân (TX/RX) | Cổng PX4 |
|---|---|---|---|
| Console NSH | USART1 | PA9 / PA10 | `/dev/ttyS0` (57600) |
| GPS NEO-M10N | USART2 | PD5 / PD6 | `/dev/ttyS1` = GPS1 |
| JDY-23 (BLE) | USART3 | PD8 / PD9 | `/dev/ttyS2` = TELEM1 |
| Dự phòng | UART4 | PD1 / PD0 | `/dev/ttyS3` = TELEM2 (chuyển từ PB8/PB9 để giữ số ttyS như Matek) |
| Thu RC (CRSF/SBUS...) | USART6 | PC6 / PC7 | `/dev/ttyS4` = `RC_SERIAL_PORT` |
| Optical flow UART | UART7 | PE8 / PE7 | `/dev/ttyS5` = TELEM3 (không còn RTS/CTS) |
| Dự phòng / Pi 5 | UART8 | PE1 / PE0 | `/dev/ttyS6` = TELEM4 |
| Pi 5 / QGC | USB OTG FS | PA11 / PA12 | `/dev/ttyACM0` |

## Chưa kiểm chứng trên phần cứng

Code mới chỉ build được, chưa chạy trên mạch thật. Những điểm cần thử khi có mạch:

- [ ] Clock 25 MHz: NSH console lên ở 57600 baud, `ver all`, USB nhận `/dev/ttyACM0`.
- [ ] Thẻ microSD gắn được (`ls /fs/microsd`), log ghi được.
- [ ] `icm20948 status`, `bmp280 status`, `hmc5883 status` / `qmc5883l status`.
- [ ] `i2cdetect -b 1`, `i2cdetect -b 2`.
- [ ] ESC: `actuator_test`, DShot (`DSHOT_CONFIG`) hoặc PWM.
- [ ] Hệ số ADC: `BAT1_V_DIV`, `BAT1_A_PER_V` theo module nguồn thực tế.
- [ ] SRF05 (`SENS_EN_SR05 = 1`), optical flow khi đã chọn cảm biến.
- [ ] Hướng gắn mạch: `SENS_BOARD_ROT`.
