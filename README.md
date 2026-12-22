# AI Auto Deco (Geode Mod cho Geometry Dash 2.2)

Mod Geode giúp **tự động trang trí (Auto Deco)** ngay khi chọn object trong Editor, kết hợp **trí tưởng tượng AI** (tự phân tích từ khóa ý tưởng của bạn và sinh bố cục ngẫu nhiên có kiểm soát) với **8 phong cách đa dạng**.

## Tính năng nổi bật
- **8 phong cách có sẵn**:
  1. `Neon / Cyberpunk` — viền phát sáng cyan-magenta, tia sáng & hạt điện tử
  2. `Nature / Forest` — rêu, lá bay, ánh sáng rừng xanh
  3. `Tech / Sci-Fi` — mạch điện, cấu trúc công nghệ, đèn báo xanh-vàng
  4. `Modern / Minimal` — hình học sạch sẽ, tương phản cao
  5. `Hell / Demon` — đỏ-cam rực lửa, glow dung nham, chi tiết sắc cạnh
  6. `Space / Galaxy` — vũ trụ tím-xanh, tinh vân & sao lấp lánh
  7. `Retro / Vaporwave` — hồng-tím-xanh pastel hoài niệm
  8. `Abstract / Pure Glow` — ánh sáng đa tầng mềm mại
- **Ô nhập ý tưởng AI (Prompt)**: hỗ trợ tiếng Việt & tiếng Anh (ví dụ: `"băng phát sáng dày"`, `"lửa đỏ"`, `"vàng tối giản"`, `"tím galaxy"`).
- **Chế độ Auto khi chọn object**: bật trong popup hoặc cài đặt mod để tự động deco ngay khi click chọn object.
- **Hỗ trợ Undo (Ctrl+Z)**: toàn bộ deco sinh ra trong một lần đều gộp chung thành 1 bước Undo để hoàn tác dễ dàng.
- **Tùy chỉnh chi tiết**: mật độ (1–10), bật/tắt Glow, Hạt sáng, Chi tiết viền.

## Cấu trúc dự án
```text
geode-ai-autodeco/
├── CMakeLists.txt
├── mod.json
├── README.md
└── src/
    ├── main.cpp           # Hook EditorUI, thêm nút AI Deco & auto-select
    ├── DecoStyles.hpp/.cpp # 8 phong cách trang trí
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
3. Nhấn nút **AI Deco** ở thanh công cụ bên phải để mở bảng chọn phong cách, nhập ý tưởng và nhấn **Tu Dong Deco**.
4. Nếu muốn tự động deco mỗi khi chọn object, hãy bật tùy chọn **Auto khi chon**.
5. Nếu chưa ưng ý, nhấn **Ctrl+Z** để hoàn tác và nhấn lại để tạo biến thể (seed) mới.
