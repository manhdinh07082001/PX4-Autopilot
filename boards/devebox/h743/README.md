# DevEBox STM32H743VIT6 — PX4 board port

Sao chép từ `boards/matek/h743` (PX4 v1.18.0, cùng chip STM32H743VIT6). Target build:

```bash
make devebox_h743_bootloader
make devebox_h743_default
```

## Đã sửa so với bản gốc
- Đường dẫn `CONFIG_ARCH_BOARD_CUSTOM_DIR`, chuỗi USB vendor/product, mô tả trong `firmware.prototype`.
- `default.px4board`: bật thêm ICM-20948, BMP280, SRF05 (HMC5883 đã nằm trong `COMMON_MAGNETOMETER`).
- `init/rc.board_sensors`: thay bằng cảm biến của dự án (bản nháp, số bus chưa đúng).
- Bỏ `extras/matek_h743_bootloader.bin` (bootloader riêng của Matek).

## Cần làm tiếp (TODO)
- [ ] `nuttx-config/include/board.h`: thạch anh HSE, clock, chân UART/SPI/I2C/SDMMC/LED theo DevEBox.
- [ ] `src/spi.cpp`: khai báo ICM-20948 trên bus SPI thực tế (`DRV_IMU_DEVTYPE_ICM20948` + chân CS, DRDY).
- [ ] `src/i2c.cpp`: bus I2C ngoài cho BMP280, HMC5883L.
- [ ] `src/timer_config.cpp`: 4 kênh timer cho ESC (DShot cần DMA).
- [ ] `src/board_config.h`: LED, ADC đo pin, số output PWM.
- [ ] `default.px4board`: map cổng serial (GPS, RC, TELEM cho uXRCE-DDS tới Pi 5).
- [ ] `firmware.prototype`: `board_id` đang giữ 1013 của Matek, nên đổi sang ID riêng khi ổn định.
- [ ] `init/rc.board_sensors`: số bus (`-b`), rotation (`-R`), lệnh SRF05.
