#include "DecoStyles.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <utility>

namespace DecoStyles {

static std::vector<DecoStylePreset> s_presets = {
    {
        "neon",
        "Neon / Cyberpunk",
        "Vien phat sang cyan-magenta ruc ro voi tia sang va hat dien tu.",
        { 0, 245, 255 },
        { 255, 0, 170 },
        { 80, 200, 255 },
        {
            { 18,  3, 2, 1.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, false, true, 1.0f, { 0, 245, 255 }, 1.0f },
            { 503, 2, 1, 0.9f, 1.05f, 0.f, 0.f, 0.f, 0.f, true, true, 0.85f, { 255, 0, 170 }, 0.7f }
        },
        {
            { 1888, 1, 0, 0.8f, 1.5f, 4.f, 4.f, 0.f, 15.f, true, false, 0.95f, { 0, 220, 255 }, 0.45f },
            { 1888, 1, -1, 1.1f, 1.8f, 8.f, 8.f, 0.f, 180.f, true, false, 0.75f, { 255, 0, 170 }, 0.35f }
        },
        {
            { 1764, 5, 3, 0.25f, 0.6f, 28.f, 28.f, 0.f, 180.f, true, false, 0.85f, { 0, 255, 255 }, 0.9f },
            { 211,  5, 2, 0.2f, 0.45f, 34.f, 34.f, 0.f, 90.f, true, false, 0.65f, { 255, 60, 200 }, 0.8f }
        },
        {
            { 579, 4, 2, 0.5f, 0.8f, 15.f, 15.f, 45.f, 90.f, true, true, 0.7f, { 255, 255, 255 }, 0.9f }
        }
    },
    {
        "nature",
        "Nature / Forest",
        "Phong cach rung xanh voi reu, la bay, anh sang mat troi am ap.",
        { 72, 185, 92 },
        { 165, 220, 95 },
        { 185, 255, 140 },
        {
            { 144, 3, 2, 0.8f, 1.1f, 3.f, 3.f, 0.f, 10.f, false, true, 0.9f, { 72, 185, 92 }, 0.95f },
            { 145, 3, 3, 0.6f, 0.95f, 12.f, 10.f, 0.f, 35.f, false, false, 0.7f, { 115, 205, 85 }, 0.9f }
        },
        {
            { 1888, 1, 0, 0.9f, 1.6f, 6.f, 6.f, 0.f, 30.f, true, false, 0.8f, { 185, 255, 140 }, 0.35f }
        },
        {
            { 1764, 5, 2, 0.25f, 0.5f, 36.f, 32.f, 0.f, 180.f, true, false, 0.75f, { 220, 255, 160 }, 0.85f },
            { 1756, 4, 2, 0.35f, 0.65f, 24.f, 22.f, 0.f, 45.f, false, false, 0.65f, { 95, 195, 75 }, 0.9f }
        },
        {
            { 1760, 4, 1, 0.5f, 0.85f, 16.f, 14.f, 0.f, 25.f, false, true, 0.65f, { 60, 140, 65 }, 0.95f }
        }
    },
    {
        "tech",
        "Tech / Sci-Fi",
        "Cau truc cong nghe cao, mach dien, luc giac va den bao xanh.",
        { 40, 180, 255 },
        { 255, 195, 45 },
        { 60, 190, 255 },
        {
            { 18,  3, 2, 1.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, false, true, 1.0f, { 40, 180, 255 }, 1.0f },
            { 211, 3, 3, 0.45f, 0.75f, 8.f, 8.f, 0.f, 0.f, false, true, 0.8f, { 25, 35, 50 }, 0.95f }
        },
        {
            { 1888, 1, 0, 0.75f, 1.3f, 3.f, 3.f, 0.f, 0.f, true, true, 0.85f, { 40, 180, 255 }, 0.4f }
        },
        {
            { 579, 5, 3, 0.2f, 0.4f, 30.f, 30.f, 0.f, 90.f, true, true, 0.7f, { 255, 195, 45 }, 0.85f },
            { 1764, 5, 2, 0.2f, 0.45f, 26.f, 26.f, 0.f, 0.f, true, false, 0.7f, { 110, 220, 255 }, 0.8f }
        },
        {
            { 1612, 4, 2, 0.55f, 0.8f, 14.f, 14.f, 0.f, 90.f, false, true, 0.75f, { 180, 215, 240 }, 0.9f }
        }
    },
    {
        "modern",
        "Modern / Minimal",
        "Thiet ke hien dai, sach se, tuong phan cao va hinh hoc tinh te.",
        { 255, 255, 255 },
        { 255, 95, 109 },
        { 255, 220, 225 },
        {
            { 211, 3, 2, 0.95f, 1.0f, 0.f, 0.f, 0.f, 0.f, false, true, 1.0f, { 255, 255, 255 }, 1.0f },
            { 579, 3, 3, 0.75f, 0.9f, 6.f, 6.f, 0.f, 0.f, false, true, 0.6f, { 255, 95, 109 }, 0.95f }
        },
        {
            { 1888, 1, -1, 0.85f, 1.25f, 2.f, 2.f, 0.f, 0.f, true, false, 0.5f, { 255, 255, 255 }, 0.22f }
        },
        {
            { 1764, 5, 2, 0.18f, 0.35f, 28.f, 28.f, 0.f, 0.f, false, false, 0.55f, { 255, 95, 109 }, 0.9f }
        },
        {
            { 211, 4, 2, 0.25f, 0.4f, 18.f, 18.f, 45.f, 0.f, false, true, 0.65f, { 255, 255, 255 }, 0.95f }
        }
    },
    {
        "hell",
        "Hell / Demon",
        "Tong do-cam ruc lua, tan tro, glow dung nham va chi tiet sac canh.",
        { 255, 55, 30 },
        { 255, 165, 20 },
        { 255, 80, 15 },
        {
            { 18,  3, 2, 1.0f, 1.05f, 0.f, 0.f, 0.f, 0.f, false, true, 1.0f, { 255, 45, 25 }, 1.0f },
            { 503, 2, 1, 0.9f, 1.1f, 2.f, 2.f, 0.f, 8.f, true, true, 0.85f, { 255, 140, 20 }, 0.75f }
        },
        {
            { 1888, 1, 0, 1.0f, 1.85f, 8.f, 8.f, 0.f, 180.f, true, false, 1.0f, { 255, 65, 20 }, 0.5f },
            { 1888, 1, -1, 0.85f, 1.4f, 6.f, 6.f, 0.f, 90.f, true, false, 0.8f, { 255, 185, 30 }, 0.35f }
        },
        {
            { 1764, 5, 3, 0.22f, 0.55f, 34.f, 36.f, 0.f, 180.f, true, false, 0.9f, { 255, 185, 40 }, 0.95f },
            { 579,  5, 2, 0.2f, 0.45f, 28.f, 28.f, 0.f, 180.f, true, false, 0.7f, { 255, 55, 20 }, 0.85f }
        },
        {
            { 103, 4, 2, 0.4f, 0.65f, 16.f, 16.f, 0.f, 45.f, false, true, 0.7f, { 95, 10, 10 }, 0.95f }
        }
    },
    {
        "space",
        "Space / Galaxy",
        "Vu tru tim-xanh tham, tinh van glow va sao lap lanh.",
        { 140, 85, 255 },
        { 70, 205, 255 },
        { 165, 110, 255 },
        {
            { 18,  3, 2, 1.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, false, true, 1.0f, { 145, 95, 255 }, 1.0f }
        },
        {
            { 1888, 1, 0, 1.1f, 2.0f, 10.f, 10.f, 0.f, 180.f, true, false, 0.95f, { 140, 85, 255 }, 0.4f },
            { 1888, 1, -1, 0.9f, 1.6f, 12.f, 12.f, 0.f, 180.f, true, false, 0.85f, { 70, 205, 255 }, 0.35f }
        },
        {
            { 1764, 5, 3, 0.15f, 0.45f, 42.f, 42.f, 0.f, 180.f, true, false, 0.95f, { 255, 255, 255 }, 0.95f },
            { 1764, 5, 2, 0.25f, 0.5f, 36.f, 36.f, 0.f, 180.f, true, false, 0.75f, { 120, 220, 255 }, 0.85f }
        },
        {
            { 211, 4, 2, 0.35f, 0.6f, 18.f, 18.f, 45.f, 90.f, true, false, 0.65f, { 215, 175, 255 }, 0.75f }
        }
    },
    {
        "retro",
        "Retro / Vaporwave",
        "Hoai niem thap nien 80 voi hong-tim-xanh pastel va luoi neon.",
        { 255, 110, 199 },
        { 72, 235, 255 },
        { 255, 130, 210 },
        {
            { 18,  3, 2, 1.0f, 1.0f, 0.f, 0.f, 0.f, 0.f, false, true, 1.0f, { 255, 110, 199 }, 1.0f },
            { 211, 2, 1, 0.95f, 1.05f, 0.f, 0.f, 0.f, 0.f, false, true, 0.75f, { 65, 25, 95 }, 0.9f }
        },
        {
            { 1888, 1, 0, 0.95f, 1.6f, 6.f, 6.f, 0.f, 0.f, true, false, 0.9f, { 255, 110, 199 }, 0.42f },
            { 1888, 1, -1, 0.85f, 1.45f, 8.f, 8.f, 0.f, 0.f, true, false, 0.8f, { 72, 235, 255 }, 0.32f }
        },
        {
            { 579, 5, 2, 0.25f, 0.45f, 30.f, 30.f, 0.f, 45.f, true, false, 0.75f, { 72, 235, 255 }, 0.9f },
            { 1764, 5, 3, 0.2f, 0.45f, 32.f, 32.f, 0.f, 90.f, true, false, 0.75f, { 255, 225, 110 }, 0.85f }
        },
        {
            { 503, 4, 2, 0.55f, 0.8f, 14.f, 14.f, 0.f, 0.f, true, true, 0.7f, { 255, 185, 235 }, 0.85f }
        }
    },
    {
        "glow",
        "Abstract / Pure Glow",
        "Trang tri anh sang da tang mem mai, phu hop nhieu the loai level.",
        { 120, 240, 255 },
        { 255, 200, 120 },
        { 180, 245, 255 },
        {
            { 503, 3, 2, 0.95f, 1.05f, 0.f, 0.f, 0.f, 0.f, true, true, 0.95f, { 120, 240, 255 }, 0.8f }
        },
        {
            { 1888, 1, 0, 1.0f, 1.75f, 6.f, 6.f, 0.f, 180.f, true, false, 1.0f, { 120, 240, 255 }, 0.45f },
            { 1888, 1, -1, 1.2f, 2.0f, 10.f, 10.f, 0.f, 180.f, true, false, 0.85f, { 255, 200, 120 }, 0.3f }
        },
        {
            { 1764, 5, 3, 0.25f, 0.6f, 34.f, 34.f, 0.f, 180.f, true, false, 0.9f, { 255, 255, 255 }, 0.85f }
        },
        {
            { 1888, 4, 2, 0.45f, 0.75f, 16.f, 16.f, 0.f, 90.f, true, false, 0.75f, { 255, 220, 160 }, 0.4f }
        }
    }
};

const std::vector<DecoStylePreset>& getAll() {
    static const bool expanded = [] {
        struct ExtraStyle {
            const char* id;
            const char* name;
            const char* description;
            ColorRGB primary;
            ColorRGB secondary;
            ColorRGB glow;
        };
        const std::array<ExtraStyle, 12> extras = {{
            {"ocean", "Ocean / Abyss", "Coral, bubbles and deep-water light.", {20, 190, 235}, {65, 245, 195}, {110, 225, 255}},
            {"sakura", "Sakura / Blossom", "Soft blossom pink with calm luminous accents.", {255, 125, 190}, {255, 220, 235}, {255, 165, 215}},
            {"arcade", "Arcade / Pixel", "Classic arcade colors and sharp blocky rhythm.", {255, 205, 45}, {255, 70, 195}, {75, 240, 255}},
            {"cyberpunk", "Cyberpunk / City", "Electric signs and futuristic city contrast.", {110, 65, 255}, {35, 230, 255}, {225, 65, 255}},
            {"ice", "Ice / Glacier", "Glacial blue, crisp edges and pale light.", {95, 205, 255}, {215, 250, 255}, {145, 235, 255}},
            {"desert", "Desert / Dune", "Sandstone, sunset amber and warm highlights.", {220, 140, 55}, {255, 205, 105}, {255, 175, 65}},
            {"ruins", "Ruins / Temple", "Ancient stone, muted gold and overgrown detail.", {170, 135, 75}, {115, 185, 105}, {235, 200, 115}},
            {"candy", "Candy / Sweet", "Playful pastel pink, mint and bright sparkle.", {255, 115, 190}, {110, 245, 205}, {255, 205, 235}},
            {"toxic", "Toxic / Reactor", "Acid green with high-contrast industrial accents.", {145, 240, 35}, {45, 205, 135}, {200, 255, 80}},
            {"steampunk", "Steampunk / Brass", "Brass machinery, copper and warm glints.", {195, 115, 55}, {245, 195, 90}, {255, 165, 75}},
            {"cloud", "Cloud / Celestial", "Bright sky tones, soft gold and airy highlights.", {125, 195, 255}, {255, 225, 140}, {215, 240, 255}},
            {"mono", "Monochrome / Graphite", "A restrained grayscale look with clean contrast.", {215, 220, 230}, {115, 125, 145}, {245, 245, 250}}
        }};

        for (auto const& extra : extras) {
            auto preset = s_presets.front();
            preset.id = extra.id;
            preset.displayName = extra.name;
            preset.description = extra.description;
            preset.primaryColor = extra.primary;
            preset.secondaryColor = extra.secondary;
            preset.glowColor = extra.glow;
            auto recolor = [&](std::vector<DecoPieceRule>& rules) {
                for (size_t i = 0; i < rules.size(); ++i) {
                    rules[i].tint = (i % 3 == 0) ? extra.primary : ((i % 3 == 1) ? extra.secondary : extra.glow);
                }
            };
            recolor(preset.baseOverlays);
            recolor(preset.glowLayers);
            recolor(preset.accentParticles);
            recolor(preset.frameDetails);
            s_presets.push_back(std::move(preset));
        }
        return true;
    }();
    (void)expanded;
    return s_presets;
}

const DecoStylePreset& getById(const std::string& id) {
    for (auto const& preset : getAll()) {
        if (preset.id == id) return preset;
    }
    return s_presets.front();
}

int getIndexById(const std::string& id) {
    auto const& styles = getAll();
    for (size_t i = 0; i < styles.size(); ++i) {
        if (styles[i].id == id) return static_cast<int>(i);
    }
    return 0;
}

std::string inferStyleId(const std::string& prompt, const std::string& fallbackId) {
    std::string text = prompt;
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    const std::pair<const char*, const char*> terms[] = {
        {"ocean", "ocean"}, {"bien", "ocean"}, {"biển", "ocean"}, {"underwater", "ocean"},
        {"sakura", "sakura"}, {"cherry blossom", "sakura"}, {"hoa anh dao", "sakura"}, {"hoa anh đào", "sakura"},
        {"arcade", "arcade"}, {"pixel", "arcade"}, {"retro", "retro"}, {"vaporwave", "retro"},
        {"cyberpunk", "cyberpunk"}, {"city", "cyberpunk"}, {"thanh pho", "cyberpunk"}, {"thành phố", "cyberpunk"},
        {"ice", "ice"}, {"glacier", "ice"}, {"bang", "ice"}, {"băng", "ice"},
        {"desert", "desert"}, {"dune", "desert"}, {"sa mac", "desert"}, {"sa mạc", "desert"},
        {"ruins", "ruins"}, {"temple", "ruins"}, {"den tho", "ruins"}, {"đền thờ", "ruins"},
        {"candy", "candy"}, {"sweet", "candy"}, {"kẹo", "candy"},
        {"toxic", "toxic"}, {"reactor", "toxic"}, {"doc hai", "toxic"}, {"độc", "toxic"},
        {"steampunk", "steampunk"}, {"brass", "steampunk"}, {"steam", "steampunk"},
        {"cloud", "cloud"}, {"celestial", "cloud"}, {"sky", "cloud"}, {"may", "cloud"}, {"mây", "cloud"},
        {"monochrome", "mono"}, {"grayscale", "mono"}, {"den trang", "mono"}, {"đen trắng", "mono"},
        {"forest", "nature"}, {"rung", "nature"}, {"rừng", "nature"},
        {"sci-fi", "tech"}, {"technology", "tech"}, {"tech", "tech"},
        {"hell", "hell"}, {"lava", "hell"}, {"fire", "hell"}, {"lua", "hell"}, {"lửa", "hell"},
        {"galaxy", "space"}, {"space", "space"}, {"vu tru", "space"}, {"vũ trụ", "space"},
        {"minimal", "modern"}, {"modern", "modern"}, {"toi gian", "modern"}, {"tối giản", "modern"},
        {"glow", "glow"}, {"abstract", "glow"}
    };
    for (auto const& [term, styleId] : terms) {
        if (text.find(term) != std::string::npos) return styleId;
    }
    return fallbackId;
}

} // namespace DecoStyles
