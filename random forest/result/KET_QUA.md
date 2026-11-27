# Kết quả Random Forest

Mô hình phân loại mỗi cửa sổ cảm biến thành `FALL=0` (bình thường) hoặc `FALL=1` (ngã). Mô hình gồm **32 cây**, độ sâu tối đa **6**, dùng 24 đặc trưng từ 6 trục MPU6500. Mỗi cửa sổ gồm 40 mẫu, dịch 10 mẫu. Tập huấn luyện có **48 recording** và tập kiểm tra có **21 recording riêng**.

## Kết quả trên tập kiểm tra

| Nhãn thật | Dự đoán FALL=0 | Dự đoán FALL=1 |
|---|---:|---:|
| FALL=0 | 1.048 | 0 |
| FALL=1 | 3 | 4 |

- **Theo cửa sổ:** Phát hiện đúng **4/7** cửa sổ ngã, recall **57,1%**. Số cửa sổ báo nhầm gồm đứng yên **0/318**, đi bộ **0/504**, chạy **0/123** và ngồi xuống **0/86**.
- **Theo sự kiện:** Khi phát lại nguyên recording, phát hiện **3/4** sự kiện ngã trong khoảng được gán nhãn, độ trễ **350–645 ms** sau mốc va chạm. `NGA (7).CSV` có dự đoán dương sau khoảng nhãn và được tính là bỏ sót. Có **0 đợt báo nhầm trên 17 recording** hoạt động thường.
- **Kiểm tra mã C:** Python và mã C của sketch cho cùng nhãn trên **3.346 cửa sổ**. Sketch đã biên dịch cho ESP32 Dev Module. Chưa kiểm thử trên bo thật.

Cửa sổ và sự kiện là hai đơn vị khác nhau. Một cú ngã có thể nằm trong nhiều cửa sổ chồng lấn. Các mốc ngã là nhãn tạm suy ra từ tín hiệu IMU và tập test chỉ có bốn sự kiện ngã.

## Đọc file nào?

| File | Dùng để xem gì? |
|---|---|
| [training_report.json](../artifacts/training_report.json) | Báo cáo gốc sau khi train, gồm thông số, ma trận nhầm lẫn và số liệu theo từng recording. |
| [test_replay.csv](../artifacts/test_replay.csv) | Dự đoán từng cửa sổ khi phát lại. So sánh `FALL_true` với `FALL_pred`. Ô `FALL_true` trống là cửa sổ ranh giới chưa rõ nhãn. |
| [firmware_verification.json](../artifacts/firmware_verification.json) | Kết quả đối chiếu dự đoán Python và C. |
| [fall_rf.joblib](../artifacts/fall_rf.joblib) | Model đã huấn luyện để Python nạp lại hoặc xuất sang C. |
| [SmartFall.ino](SmartFall/SmartFall.ino) | Sketch đã nhúng model, mở bằng Arduino IDE để nạp ESP32. |
