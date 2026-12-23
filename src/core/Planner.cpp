#include "Deco.hpp"
#include "../ai/Brain.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <random>
#include <set>
#include <tuple>

namespace deco {
namespace {

constexpr float CELL = 30.f;

// Tu viet phan phoi ngau nhien: std::uniform_*_distribution cho ket qua khac
// nhau giua cac thu vien chuan, lam seed khong tai lap duoc tren moi nen tang.
struct Rng {
    std::mt19937 gen;
    float unit() { return static_cast<float>(gen() >> 8) / 16777216.f; }
    float range(float a, float b) { return a + (b - a) * unit(); }
    bool chance(float p) { return unit() < p; }
};

Color lerp(Color a, Color b, float t) {
    auto f = [&](uint8_t x, uint8_t y) { return static_cast<uint8_t>(std::lround(x + (y - x) * t)); };
    return { f(a.r, b.r), f(a.g, b.g), f(a.b, b.b) };
}

// Lam tron do mo de so kenh mau can dung luon nho.
float quantize(float v) {
    return std::clamp(std::round(v * 10.f) / 10.f, 0.1f, 1.f);
}

using Cell = std::pair<int, int>;
Cell cellOf(float x, float y, float size) {
    return { static_cast<int>(std::floor(x / size)), static_cast<int>(std::floor(y / size)) };
}

// Object 211 la khoi mau dac 30x30, keo scale X/Y rieng de lam loi, vien va vach.
constexpr int SOLID_ID = 211;

struct Point { float x, y; };

// Xoay theo chieu kim dong ho (giong cocos2d).
Point rotate(float x, float y, float degrees) {
    float r = degrees * 3.14159265f / 180.f;
    return { x * std::cos(r) + y * std::sin(r), -x * std::sin(r) + y * std::cos(r) };
}

// Tra cuu nhanh: diem co nam trong block nao khac khong.
class BlockGrid {
    std::map<Cell, std::vector<Target const*>> m_cells;
public:
    explicit BlockGrid(std::vector<Target> const& targets) {
        for (auto const& t : targets) {
            if (t.kind == Kind::Block) m_cells[cellOf(t.x, t.y, 120.f)].push_back(&t);
        }
    }
    bool covered(float x, float y, Target const& self) const {
        auto c = cellOf(x, y, 120.f);
        for (int i = -1; i <= 1; ++i) for (int j = -1; j <= 1; ++j) {
            auto it = m_cells.find({ c.first + i, c.second + j });
            if (it == m_cells.end()) continue;
            for (auto const* t : it->second) {
                if (t == &self) continue;
                auto local = rotate(x - t->x, y - t->y, -t->rotation);
                if (std::abs(local.x) <= t->width / 2 && std::abs(local.y) <= t->height / 2) return true;
            }
        }
        return false;
    }
};

// Loi toi, vien sang o canh lo ra ngoai, vach sang ben trong.
void buildStructure(Plan& plan, Target const& t, BlockGrid const& grid,
                    Color edge, Color light, bool bars) {
    Color const core = lerp(edge, {0,0,0}, .86f);
    float const w = t.width, h = t.height;

    // (x, y) va goc la toa do cuc bo cua block goc.
    auto rect = [&](Role role, float x, float y, float width, float height, float angle,
                    int order, Color color) {
        auto p = rotate(x, y, t.rotation);
        plan.items.push_back({ role, SOLID_ID, t.x + p.x, t.y + p.y, width / CELL,
            t.rotation + angle, zlayer::B1, order, color, 1.f, false, height / CELL });
    };

    if (t.kind == Kind::Spike) {
        float const length = std::hypot(w / 2, h);
        float const angle = std::atan2(h, w / 2) * 180.f / 3.14159265f;
        rect(Role::Edge, -w / 4, 0, length, 2.f, -angle, 3, edge);
        rect(Role::Edge, w / 4, 0, length, 2.f, angle, 3, edge);
        if (bars) rect(Role::Frame, 0, -h / 4, w / 5, h / 5, 0, 4, light);
        return;
    }

    rect(Role::Core, 0, 0, w, h, 0, 1, core);

    float const thick = 2.f;
    auto open = [&](float x, float y) {
        auto p = rotate(x, y, t.rotation);
        return !grid.covered(t.x + p.x, t.y + p.y, t);
    };
    bool const top = open(0, h / 2 + 2), bottom = open(0, -h / 2 - 2);
    bool const left = open(-w / 2 - 2, 0), right = open(w / 2 + 2, 0);

    if (top) rect(Role::Edge, 0, (h - thick) / 2, w, thick, 0, 3, edge);
    if (bottom) rect(Role::Edge, 0, -(h - thick) / 2, w, thick, 0, 3, edge);
    if (left) rect(Role::Edge, -(w - thick) / 2, 0, thick, h, 0, 3, edge);
    if (right) rect(Role::Edge, (w - thick) / 2, 0, thick, h, 0, 3, edge);

    // Vach ngang duoi canh tren: diem nhan cua be mat dung duoc.
    if (bars && top) {
        rect(Role::Frame, 0, h / 2 - h * .2f, w * .72f, h * .08f, 0, 4, light);
        rect(Role::Frame, 0, h / 2 - h * .34f, w * .72f, h * .05f, 0, 4, edge);
    }
}

} // namespace

Plan makePlan(std::vector<Target> const& targets, Options const& options) {
    Plan plan;
    if (targets.empty()) return plan;

    auto prompt = ai::understand(options.prompt);
    Style const& main = styleById(prompt.styleId.empty() ? options.styleId : prompt.styleId);
    Style const* mix = nullptr;
    if (!options.mixStyleId.empty() && options.mixStyleId != main.id) {
        mix = &styleById(options.mixStyleId);
    }
    plan.styleName = main.name + (mix ? " + " + mix->name : "");

    float const k = std::clamp(options.intensity / 100.f * prompt.intensityMul, 0.f, 1.f);
    float const mixChance = std::clamp(options.mixPercent / 100.f, 0.f, 1.f);

    Rng rng { std::mt19937(options.seed) };

    float minX = targets[0].x, maxX = targets[0].x;
    for (auto const& t : targets) {
        minX = std::min(minX, t.x);
        maxX = std::max(maxX, t.x);
    }

    std::set<std::tuple<int, int, int>> overlaid;   // x, y, goc xoay
    std::set<Cell> glowCells, accentCells, backCells;

    BlockGrid const grid(targets);

    for (auto const& t : targets) {
        Style const& s = (mix && rng.chance(mixChance)) ? *mix : main;
        float const size = std::clamp(t.scale, 0.25f, 4.f);
        float const sc = size * prompt.scaleMul;

        // Gradient 4 buoc theo chieu ngang vung chon.
        float const u = maxX > minX ? (t.x - minX) / (maxX - minX) : 0.f;
        float const step = std::round(u * 3.f) / 3.f;
        Color const base = prompt.hasColor ? prompt.color : lerp(s.primary, s.secondary, step);
        Color const second = prompt.hasColor ? lerp(prompt.color, {255,255,255}, .35f) : s.secondary;
        Color const spark = prompt.hasColor ? lerp(prompt.color, {255,255,255}, .6f) : s.accent;

        auto add = [&](Role role, int id, float x, float y, float scale, float rot,
                       int layer, int order, Color c, float opacity, bool blend) {
            plan.items.push_back({ role, id, x, y, scale, rot, layer, order, c, quantize(opacity), blend });
        };

        // Moi vi tri chi dung mot lan.
        auto key = std::make_tuple((int)std::lround(t.x), (int)std::lround(t.y), (int)std::lround(t.rotation));
        bool const first = !options.optimize || overlaid.insert(key).second;

        if (options.structure && t.kind != Kind::Other) {
            if (first) buildStructure(plan, t, grid, base, lerp(spark, {255,255,255}, .5f), options.frame);
        } else {
            if (first) {
                add(Role::Overlay, s.overlayId, t.x, t.y, size, t.rotation, zlayer::B1, 2, base, 1.f, false);
            }
            if (options.frame && rng.chance(k * .8f)) {
                add(Role::Frame, s.frameId, t.x, t.y, sc * rng.range(.6f, .9f), t.rotation,
                    zlayer::B1, 3, second, .8f, false);
            }
        }

        if (options.glow && k > 0.f
            && (!options.optimize || glowCells.insert(cellOf(t.x, t.y, CELL * 2)).second)) {
            add(Role::Glow, 1888, t.x + rng.range(-4, 4), t.y + rng.range(-4, 4),
                sc * rng.range(1.f, 1.3f + .5f * k), 0.f, zlayer::B2, 0, base,
                s.glowOpacity * prompt.glowMul, s.additiveGlow);
        }

        if (options.effects) {
            float expected = 2.2f * k * s.accentRate;
            int count = static_cast<int>(expected) + (rng.chance(expected - std::floor(expected)) ? 1 : 0);
            for (int i = 0; i < count; ++i) {
                // Chi dat o vanh ngoai block de khong che loi choi.
                float angle = rng.range(0.f, 6.2831853f);
                float dist = rng.range(.75f, 1.4f) * CELL * size;
                float x = t.x + std::cos(angle) * dist;
                float y = t.y + std::sin(angle) * dist;
                float scale = sc * rng.range(.18f, .5f);
                float rot = rng.range(-180.f, 180.f);
                if (options.optimize && !accentCells.insert(cellOf(x, y, CELL / 2)).second) continue;
                add(Role::Accent, i % 2 ? s.accentIdB : s.accentIdA, x, y, scale, rot,
                    zlayer::B2, 2, spark, .8f, s.additiveGlow);
            }
        }

        // Nen: mot cum moi o 5x5 block, hai lop xa/gan de tao chieu sau.
        if (options.background && k > 0.f && backCells.insert(cellOf(t.x, t.y, CELL * 5)).second) {
            add(Role::Background, s.backdropId, t.x + rng.range(-45, 45), t.y + rng.range(30, 105),
                rng.range(2.5f, 3.5f), rng.range(-20.f, 20.f), zlayer::B4, 0,
                lerp(s.secondary, {0,0,0}, .45f), .3f, false);
            if (rng.chance(k)) {
                add(Role::Background, s.backdropId, t.x + rng.range(-75, 75), t.y + rng.range(15, 75),
                    rng.range(1.2f, 2.f), rng.range(-45.f, 45.f), zlayer::B3, 0,
                    lerp(base, {0,0,0}, .3f), .3f, false);
            }
        }
    }

    size_t const limit = static_cast<size_t>(std::max(options.maxObjects, 0));
    if (plan.items.size() > limit) {
        // Cat nen va hat truoc, giu lop phu va vien.
        std::stable_sort(plan.items.begin(), plan.items.end(),
            [](auto const& a, auto const& b) { return a.role < b.role; });
        plan.trimmed = static_cast<int>(plan.items.size() - limit);
        plan.items.erase(plan.items.begin() + limit, plan.items.end());
    }
    return plan;
}

} // namespace deco
