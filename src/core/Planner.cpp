#include "Deco.hpp"

#include <algorithm>
#include <cmath>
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

} // namespace

Plan makePlan(std::vector<Target> const& targets, Options const& options) {
    Plan plan;
    if (targets.empty()) return plan;

    auto prompt = parsePrompt(options.prompt);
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

        // Lop phu nam dung tren block, moi vi tri chi mot lan.
        auto key = std::make_tuple((int)std::lround(t.x), (int)std::lround(t.y), (int)std::lround(t.rotation));
        if (!options.optimize || overlaid.insert(key).second) {
            add(Role::Overlay, s.overlayId, t.x, t.y, size, t.rotation, zlayer::B1, 2, base, 1.f, false);
        }

        if (options.frame && rng.chance(k * .8f)) {
            add(Role::Frame, s.frameId, t.x, t.y, sc * rng.range(.6f, .9f), t.rotation,
                zlayer::B1, 3, second, .8f, false);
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
