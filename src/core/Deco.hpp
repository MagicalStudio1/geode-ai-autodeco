// Planner thuan C++ (khong phu thuoc Geode) de co the test tren may tinh.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace deco {

struct Color {
    uint8_t r = 255, g = 255, b = 255;
    bool operator==(Color const&) const = default;
};

// Thu tu = do uu tien khi phai cat bot vi vuot gioi han object.
enum class Role { Core, Edge, Overlay, Frame, Glow, Accent, Background };

// Hinh dang block goc, quyet dinh cach dung cau truc.
enum class Kind { Block, Spike, Other };

// Gia tri ZLayer cua GD 2.2.
namespace zlayer {
    constexpr int B4 = -3, B3 = -1, B2 = 1, B1 = 3, T1 = 5;
}

struct Style {
    std::string id, name, description;
    Color primary, secondary, accent;
    int overlayId;      // phu len block
    int frameId;        // chi tiet vien
    int accentIdA;      // hat / diem nhan
    int accentIdB;
    int backdropId;     // hinh lon phia sau
    float accentRate;   // he so so luong hat (0..1.5)
    float glowOpacity;  // 0..1
    bool additiveGlow;
};

std::vector<Style> const& styles();
Style const& styleById(std::string const& id);   // khong thay -> phong cach dau tien
int styleIndex(std::string const& id);           // khong thay -> 0

struct PromptResult {
    std::string styleId;            // rong = prompt khong nhac phong cach nao
    bool hasColor = false;
    Color color;
    float intensityMul = 1.f;
    float glowMul = 1.f;
    float scaleMul = 1.f;
};

PromptResult parsePrompt(std::string const& prompt);
// Chu thuong, bo dau, tu cach nhau mot dau cach (co dau cach o hai dau).
std::string normalizePrompt(std::string const& prompt);

struct Target {
    float x = 0, y = 0;
    float scale = 1;
    float rotation = 0;
    Kind kind = Kind::Block;
    float width = 30, height = 30;   // da nhan scale
};

struct Options {
    std::string styleId = "ocean";
    std::string mixStyleId;         // rong = khong tron
    int mixPercent = 30;            // ti le phong cach thu hai
    int intensity = 55;             // 0..100
    bool glow = true;
    bool background = true;
    bool effects = true;            // hat sang / diem nhan
    bool frame = true;
    bool optimize = true;
    bool structure = true;          // loi toi + vien sang + vach sang
    int maxObjects = 1500;
    std::string prompt;
    uint32_t seed = 1;
};

struct Placement {
    Role role;
    int objectId;
    float x, y, scale, rotation;
    int zLayer, zOrder;
    Color color;
    float opacity;
    bool blending;
    float scaleY = 0;   // 0 = bang scale (scale la truc X)

    float sy() const { return scaleY > 0 ? scaleY : scale; }
};

struct Plan {
    std::vector<Placement> items;
    int trimmed = 0;                // so object bi cat do gioi han
    std::string styleName;
};

Plan makePlan(std::vector<Target> const& targets, Options const& options);

} // namespace deco
