## Tạo lại model và sketch

Chạy các lệnh sau từ thư mục gốc của repo:

```sh
python -m pip install "./random forest"
python "random forest/scripts/prepare_data.py"
python "random forest/scripts/train_rf.py"
python "random forest/scripts/export_firmware.py"
python "random forest/scripts/verify_firmware.py" --cc gcc
```

Có thể thay `--cc gcc` bằng `--cc clang` hoặc `--cc zig cc` nếu máy có trình biên dịch tương ứng. Lệnh kiểm tra biên dịch mã suy luận trong chính sketch và replay các recording. Kiểm tra bao gồm đầu vào CSV và giá trị thanh ghi dựng lại từ CSV.

`data/processed/fall_events.csv` lưu nhãn ngã tạm suy ra từ IMU. Các lệnh đọc `data/raw/` và ghi dữ liệu xử lý ở `data/processed/`. Lệnh xuất tạo `random forest/firmware/esp32/generated/fall_model.h` bằng emlearn rồi ghép với `random forest/firmware/esp32/SmartFall.ino.in` thành `random forest/result/SmartFall/SmartFall.ino`. Sửa template khi cần tạo lại sketch với cấu hình khác. [Tài liệu xuất model emlearn](https://emlearn.readthedocs.io/en/latest/tree_based_models.html)

Hướng dẫn nạp cho sinh viên nằm trong [result](result/README.md).
