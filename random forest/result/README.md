# SmartFall

Demo giáo dục phát hiện ngã bằng MPU6500 và Random Forest trên ESP32. Bo đọc cảm biến và in `FALL=0` hoặc `FALL=1` qua Serial.

## Nạp bằng Arduino IDE

1. Mở [SmartFall.ino](SmartFall/SmartFall.ino) trong thư mục `SmartFall/`. Sketch đã nhúng model và dùng thư viện `Wire` có sẵn trong ESP32 core.
2. Nối GY-91 với ESP32. Với ESP32 Dev Module và breakout dùng nguồn 3,3 V, dùng các chân dưới đây. Nếu bo dùng chân I²C khác, sửa `SDA_PIN` và `SCL_PIN` trong sketch.
3. Trong Arduino IDE, chọn đúng bo và đúng cổng. Cấu hình đã biên dịch thử là **ESP32 Dev Module** với `esp32 by Espressif Systems` 3.3.8. Bấm **Upload**.
4. Mở **Serial Monitor** ở **115200 baud**. Dòng đầu tiên xuất hiện sau khoảng 2 giây lấy mẫu, sau đó một dòng mỗi khoảng 0,5 giây.

| GY-91 | ESP32 Dev Module |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

`FALL=1` là dự đoán dương của cửa sổ hiện tại. Nhiều cửa sổ liền nhau có thể cùng báo `1` cho một sự kiện. Gắn cảm biến cùng vị trí và hướng như khi thu dữ liệu. Nếu Serial in `ERROR=MPU6500_INIT`, kiểm tra dây, nguồn và chip trên module. Sketch tìm MPU6500 tại địa chỉ I²C `0x68` hoặc `0x69` và kiểm tra `WHO_AM_I=0x70`. [Tài liệu MPU6500](https://product.tdk.com/en/search/sensor/mortion-inertial/imu/info?part_no=MPU-6500)

## Kết quả Random Forest

Mở [KET_QUA.md](KET_QUA.md) để xem ma trận nhầm lẫn, số lần phát hiện ngã và cách đọc các file kết quả. Pipeline và báo cáo gốc nằm trong [random forest](../README.md).
