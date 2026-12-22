#include "Deco.hpp"

#include <cctype>
#include <initializer_list>

namespace deco {
namespace {

// Ha chu thuong va bo dau tieng Viet, tach tu bang dau cach: " bang phat sang ".
std::string normalize(std::string const& s) {
    static std::pair<char const*, char> const groups[] = {
        {"àáảãạăằắẳẵặâầấẩẫậÀÁẢÃẠĂẰẮẲẴẶÂẦẤẨẪẬ", 'a'},
        {"èéẻẽẹêềếểễệÈÉẺẼẸÊỀẾỂỄỆ", 'e'},
        {"ìíỉĩịÌÍỈĨỊ", 'i'},
        {"òóỏõọôồốổỗộơờớởỡợÒÓỎÕỌÔỒỐỔỖỘƠỜỚỞỠỢ", 'o'},
        {"ùúủũụưừứửữựÙÚỦŨỤƯỪỨỬỮỰ", 'u'},
        {"ỳýỷỹỵỲÝỶỸỴ", 'y'},
        {"đĐ", 'd'},
    };

    std::string out = " ";
    auto space = [&] { if (out.back() != ' ') out += ' '; };
    for (size_t i = 0; i < s.size();) {
        unsigned char c = s[i];
        size_t len = c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : 4;
        if (len == 1) {
            if (std::isalnum(c)) out += static_cast<char>(std::tolower(c));
            else space();
        } else {
            std::string ch = s.substr(i, len);
            // Dau to hop (U+0300..U+036F) tu bo go NFD: bo qua.
            bool combining = len == 2 && (c == 0xCC || (c == 0xCD && (unsigned char)ch[1] < 0xB0));
            if (!combining) {
                char base = 0;
                for (auto const& [set, b] : groups) {
                    if (std::string(set).find(ch) != std::string::npos) { base = b; break; }
                }
                if (base) out += base;
                else space();
            }
        }
        i += len;
    }
    space();
    return out;
}

} // namespace

PromptResult parsePrompt(std::string const& prompt) {
    PromptResult r;
    std::string p = normalize(prompt);
    if (p == " ") return r;

    // Chi khop nguyen tu, tranh "do" khop "don gian" hay "to" khop "toi gian".
    auto has = [&](std::initializer_list<char const*> words) {
        for (auto w : words) {
            if (p.find(" " + std::string(w) + " ") != std::string::npos) return true;
        }
        return false;
    };

    // Phong cach (cum dai dat truoc cum ngan).
    if (has({"deep ocean", "day bien", "bien sau"})) r.styleId = "deep-ocean";
    else if (has({"ocean", "dai duong", "bien"})) r.styleId = "ocean";
    else if (has({"sakura", "anh dao"})) r.styleId = "sakura";
    else if (has({"retro", "arcade"})) r.styleId = "retro";
    else if (has({"cyberpunk", "neon"})) r.styleId = "cyberpunk";
    else if (has({"hell", "dia nguc", "demon"})) r.styleId = "hell";
    else if (has({"space", "vu tru", "galaxy"})) r.styleId = "space";
    else if (has({"nature", "thien nhien", "rung", "forest"})) r.styleId = "nature";
    else if (has({"ice", "bang", "tuyet"})) r.styleId = "ice";
    else if (has({"volcano", "nui lua", "dung nham", "lava"})) r.styleId = "volcano";
    else if (has({"ancient", "co dai", "den tho"})) r.styleId = "ancient";
    else if (has({"tech", "technology", "cong nghe"})) r.styleId = "technology";
    else if (has({"heaven", "thien duong"})) r.styleId = "heaven";
    else if (has({"abstract", "truu tuong"})) r.styleId = "abstract";
    else if (has({"industrial", "cong nghiep", "nha may"})) r.styleId = "industrial";
    else if (has({"vaporwave"})) r.styleId = "vaporwave";
    else if (has({"fantasy", "huyen ao", "phep thuat"})) r.styleId = "fantasy";
    else if (has({"monochrome", "don sac", "den trang"})) r.styleId = "monochrome";

    auto setColor = [&](Color c) { r.hasColor = true; r.color = c; };
    // "den trang", "nui lua"... la ten phong cach, khong phai mau.
    if (has({"xanh la", "xanh luc", "green"})) setColor({85,235,115});
    else if (has({"xanh lam", "xanh duong", "xanh bien", "blue"})) setColor({50,140,255});
    else if (has({"xanh ngoc", "cyan"})) setColor({70,235,255});
    else if (has({"mau do", "tone do", "lua do", "do ruc", "red"}) || p == " do ") setColor({255,60,35});
    else if (has({"vang", "gold", "yellow"})) setColor({255,210,65});
    else if (has({"tim", "purple", "violet"})) setColor({185,95,255});
    else if (has({"hong", "pink"})) setColor({255,120,205});
    else if (has({"mau cam", "orange"})) setColor({255,140,40});
    else if (has({"mau trang", "white"})) setColor({245,245,250});

    if (has({"glow nhe", "it glow", "sang nhe"})) r.glowMul = 0.6f;
    else if (has({"glow", "phat sang", "ruc", "ruc ro", "bright"})) r.glowMul = 1.4f;

    if (has({"nhieu", "day dac", "dense", "phuc tap"}) || (has({"day"}) && !has({"day bien"}))) r.intensityMul = 1.45f;
    else if (has({"it", "toi gian", "don gian", "minimal", "clean", "thoang"})) r.intensityMul = 0.55f;

    if (has({"to", "lon", "big", "giant"})) r.scaleMul = 1.3f;
    return r;
}

} // namespace deco
