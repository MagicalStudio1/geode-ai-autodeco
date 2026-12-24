# AI Auto Deco (Geode Mod cho Geometry Dash 2.2)

Mod Geode giúp **tự động trang trí (Auto Deco)** ngay khi chọn object trong Editor. Bộ máy AI quy tắc chạy hoàn toàn **offline**, phân tích prompt tiếng Việt/Anh, kết hợp style, màu sắc, mật độ và seed để sinh bố cục có kiểm soát — **không cần API, tài khoản dịch vụ hay API key**. Có 20 phong cách và giới hạn an toàn số object mỗi lần tạo.

## Tính năng nổi bật
- **20 phong cách**: Neon, Nature, Tech, Modern, Hell, Space, Retro, Abstract Glow, Ocean, Sakura, Arcade, Cyberpunk, Ice, Desert, Ruins, Candy, Toxic, Steampunk, Cloud và Monochrome. Prompt có thể tự suy ra style; nếu không khớp chủ đề nào, style đang chọn được giữ nguyên.
- **Ô nhập ý tưởng AI (Prompt)**: hỗ trợ tiếng Việt & tiếng Anh (ví dụ: `"băng phát sáng dày"`, `"lửa đỏ"`, `"vàng tối giản"`, `"tím galaxy"`).
- **Preview trước khi áp dụng**: object xem trước hiển thị mờ trong Editor; Apply mới xác nhận và thêm một bước Undo, Cancel hoặc đóng popup sẽ xóa preview.
- **Tự mở preview khi chọn object**: tùy chọn trong popup/cài đặt mở AI Deco và tạo preview tự động, nhưng không áp dụng nếu chưa nhấn Apply.
- **Hỗ trợ Undo (Ctrl+Z)**: mỗi lần Apply được gộp thành một bước Undo.
- **Tùy chỉnh chi tiết**: mật độ (1–10), bật/tắt Glow, Hạt sáng, Chi tiết viền.

## Cấu trúc dự án
```text
geode-ai-autodeco/
├── CMakeLists.txt
├── mod.json
├── README.md
└── src/
    ├── main.cpp           # Hook EditorUI, thêm nút AI Deco & auto-select
    ├── DecoStyles.hpp/.cpp # 20 phong cách và nhận diện style từ prompt offline
    ├── AIDecoEngine.hpp/.cpp # Bộ máy sinh deco + phân tích prompt AI
    └── DecoPopup.hpp/.cpp # Giao diện popup trong Editor
```

## Cách build file `.geode`

1. Cài đặt **Geode CLI** và **Geode SDK** (tham khảo https://docs.geode-sdk.org/).
2. Đặt biến môi trường `GEODE_SDK` trỏ tới thư mục SDK.
3. Chạy lệnh build trong thư mục `geode-ai-autodeco`:
   ```bash
   geode build
   ```
4. File `.geode` sẽ nằm trong thư mục `build/`. Copy vào thư mục `geode/mods/` của Geometry Dash và khởi động lại game.

## Cách sử dụng trong game
1. Mở một level bất kỳ trong **Editor**.
2. Chọn 1 hoặc nhiều object bạn muốn trang trí.
3. Nhấn **AI Deco** ở thanh công cụ bên phải, chọn phong cách/ý tưởng rồi nhấn **Preview**.
4. Xem kết quả trong level; nhấn **Apply** để giữ và có thể dùng **Ctrl+Z**, hoặc **Cancel**/đóng popup để bỏ preview.
5. Bật **Auto khi chon** nếu muốn mở popup và tạo preview tự động khi chọn object.
