# AI Auto Deco (Geode mod cho Geometry Dash 2.2091)

Tự động trang trí block đang chọn trong Editor. Chạy **offline**, không cần API.

## AI trong mod
- Mạng nơ-ron nhỏ (`src/ai/Brain.*`) đoán phong cách, màu, mức độ từ câu mô tả. Huấn luyện bằng câu tổng hợp (`tools/train_brain.py`), không phải mô hình ngôn ngữ lớn.
- Bộ học sở thích (`src/ai/Taste.*`) học từ **Giữ / Thử lại / Bỏ**, dùng cho nút **AI chọn**.
- Việc đặt object vẫn theo luật.

## v1.1
- 20 phong cách: Ocean, Sakura, Retro, Cyberpunk, Hell, Space, Nature, Ice, Minimalist, Extreme Glow, Ancient, Technology, Heaven, Volcano, Abstract, Industrial, Vaporwave, Deep Ocean, Fantasy, Monochrome.
- Trộn 2 phong cách (10–50%), mức chi tiết 0–100%, seed tái lập được.
- Bật/tắt Glow, Background, Hiệu ứng (hạt), Viền, Tối ưu.
- Ô ý tưởng tiếng Việt (có/không dấu) và tiếng Anh, ví dụ `Ocean xanh lam, glow nhẹ`.
- Deco có cấu trúc: lõi tối, viền sáng ở cạnh lộ ra, vạch sáng; gai được viền hai cạnh.
- Popup có lưới chọn phong cách và khung xem trước sơ đồ; nút **Xóa deco**.
- Xem trước: **Giữ / Thử lại / Bỏ**. Vẫn dùng được Undo (Ctrl+Z).
- Màu được gán qua color channel (800–999) nên lưu cùng level.
- Deco đặt NoTouch, không ảnh hưởng lối chơi; giới hạn số object mỗi lần.

## Cách dùng
1. Chọn các block trong Editor, nhấn **AI Deco**.
2. Chọn phong cách, nhấn **Xem trước** (hoặc **AI chọn**).
3. Trên thanh phía trên, chọn **Giữ**, **Thử lại** hoặc **Bỏ**.

## Build
```bash
geode build
```
Hoặc push lên GitHub, workflow `Build Geode Mod` sẽ build Win64, Android64, MacOS.

Test phần lõi (không cần Geode):
```bash
g++ -std=c++20 tests/test_core.cpp src/core/*.cpp src/ai/*.cpp -o test_core && ./test_core
```

## Cấu trúc
- `src/core/` — phong cách, đọc ý tưởng, lập kế hoạch đặt object (C++ thuần)
- `src/AIDecoEngine.*` — tạo object, color channel, Undo
- `src/PreviewBar.*`, `src/DecoPopup.*`, `src/main.cpp` — giao diện

## Chưa có
Pulse/Move/Camera trigger, Music Sync, AI Repair, Style Learning, kết nối Gemini.
