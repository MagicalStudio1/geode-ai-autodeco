#include "Deco.hpp"

namespace deco {

// Object ID duoc lay tu ban v1.0 cua mod. Can xem truc tiep trong game de tinh chinh.
std::vector<Style> const& styles() {
    static std::vector<Style> const list = {
        // id, ten, mo ta, mau chinh, mau phu, mau nhan, overlay, frame, hatA, hatB, nen, ti le hat, glow, additive
        { "ocean", "Ocean", "Xanh bien, bong bong, tia sang duoi nuoc", {30,140,255}, {60,220,255}, {255,110,180}, 18, 503, 1764, 1888, 1888, 1.0f, .45f, true },
        { "sakura", "Sakura", "Hong pastel, canh hoa, anh sang diu", {255,140,200}, {255,200,225}, {255,240,245}, 18, 1760, 1764, 1756, 1888, 1.1f, .35f, true },
        { "retro", "Retro", "Arcade, luoi neon, hinh khoi co dien", {255,60,200}, {60,220,255}, {255,215,60}, 211, 503, 579, 1764, 211, .7f, .35f, true },
        { "cyberpunk", "Cyberpunk", "Tim va xanh dien, bien neon", {150,60,255}, {0,230,255}, {255,0,170}, 18, 503, 1764, 211, 1888, .9f, .48f, true },
        { "hell", "Hell", "Do den, dung nham, gai goc", {235,35,20}, {255,130,20}, {95,10,10}, 18, 103, 1764, 579, 1888, .9f, .5f, true },
        { "space", "Space", "Sao, tinh van, bui vu tru", {140,85,255}, {70,130,255}, {255,255,255}, 18, 211, 1764, 1764, 1888, 1.4f, .4f, true },
        { "nature", "Nature", "Reu, day leo, anh sang xanh", {72,185,92}, {165,220,95}, {255,240,120}, 144, 1760, 1756, 1764, 1888, .9f, .35f, true },
        { "ice", "Ice", "Pha le, tuyet, tong xanh lanh", {120,200,255}, {220,245,255}, {255,255,255}, 18, 579, 1764, 579, 1888, 1.0f, .42f, true },
        { "minimalist", "Minimalist", "It object, hinh sach, thoang", {235,235,240}, {150,150,160}, {255,255,255}, 211, 579, 1764, 1764, 211, .2f, .2f, false },
        { "extreme-glow", "Extreme Glow", "Vien sang manh, tuong phan cao", {255,40,255}, {40,120,255}, {0,255,255}, 503, 503, 1888, 1764, 1888, 1.0f, .75f, true },
        { "ancient", "Ancient", "Den tho, da co, anh vang", {190,140,75}, {235,195,110}, {110,140,70}, 211, 1612, 1756, 1764, 1888, .6f, .3f, true },
        { "technology", "Technology", "Mach dien, bang dieu khien", {0,200,220}, {20,90,120}, {90,255,235}, 18, 1612, 579, 1764, 211, .7f, .4f, true },
        { "heaven", "Heaven", "May, trang va vang", {255,252,240}, {255,220,120}, {255,240,180}, 211, 503, 1764, 1888, 1888, .8f, .55f, true },
        { "volcano", "Volcano", "Da nong, khoi, anh cam do", {255,110,20}, {170,40,15}, {255,205,50}, 18, 103, 1764, 579, 1888, 1.0f, .52f, true },
        { "abstract", "Abstract", "Hinh hoc tu do, mau sang tao", {0,220,255}, {255,215,0}, {255,50,190}, 211, 579, 579, 211, 211, .8f, .38f, true },
        { "industrial", "Industrial", "Banh rang, ong dan, kim loai", {150,120,95}, {95,85,80}, {255,185,20}, 211, 1612, 579, 103, 1612, .5f, .25f, false },
        { "vaporwave", "Vaporwave", "Hong tim, hoang hon, luoi", {255,60,210}, {120,60,255}, {255,190,140}, 18, 503, 579, 1764, 1888, .6f, .5f, true },
        { "deep-ocean", "Deep Ocean", "Xanh dam, sinh vat phat sang", {15,60,170}, {10,110,190}, {90,255,230}, 18, 1760, 1764, 1888, 1888, .9f, .35f, true },
        { "fantasy", "Fantasy", "Pha le, phep thuat", {120,80,255}, {230,80,255}, {120,230,255}, 18, 579, 1764, 579, 1888, 1.1f, .48f, true },
        { "monochrome", "Monochrome", "Den trang, tuong phan manh", {255,255,255}, {110,110,110}, {210,210,210}, 211, 579, 1764, 579, 211, .5f, .3f, false },
    };
    return list;
}

int styleIndex(std::string const& id) {
    auto const& all = styles();
    for (size_t i = 0; i < all.size(); ++i) {
        if (all[i].id == id) return static_cast<int>(i);
    }
    return 0;
}

Style const& styleById(std::string const& id) {
    return styles()[styleIndex(id)];
}

} // namespace deco
