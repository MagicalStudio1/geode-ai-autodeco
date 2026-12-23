#include "Taste.hpp"

#include <algorithm>
#include <cmath>
#include <random>
#include <sstream>

namespace ai {
namespace {

std::array<float, Taste::SIZE> features(deco::Options const& o) {
    std::array<float, Taste::SIZE> x {};
    float const k = o.intensity / 100.f - .5f;
    x[0] = 1.f;
    x[1 + deco::styleIndex(o.styleId)] = 1.f;   // 1..20
    x[21] = 2 * k;
    x[22] = 4 * k * k;
    x[23] = o.glow;
    x[24] = o.background;
    x[25] = o.effects;
    x[26] = o.structure;
    x[27] = !o.mixStyleId.empty();
    return x;
}

} // namespace

float Taste::score(deco::Options const& o) const {
    auto x = features(o);
    float z = 0;
    for (int i = 0; i < SIZE; ++i) z += m_weights[i] * x[i];
    return 1.f / (1.f + std::exp(-z));
}

void Taste::learn(deco::Options const& o, bool kept) {
    auto x = features(o);
    float const error = (kept ? 1.f : 0.f) - score(o);
    for (int i = 0; i < SIZE; ++i) m_weights[i] += .3f * (error * x[i] - .01f * m_weights[i]);
    ++m_samples;
}

deco::Options Taste::suggest(deco::Options base, uint32_t seed, bool keepStyle) const {
    std::mt19937 rng(seed);
    auto unit = [&] { return static_cast<float>(rng() >> 8) / 16777216.f; };
    // It du lieu thi kham pha nhieu, nhieu du lieu thi bam so thich.
    float const explore = std::max(.15f, 1.f / (1.f + m_samples / 8.f));

    deco::Options best = base;
    float bestScore = -1.f;
    for (int i = 0; i < 40; ++i) {
        auto c = base;
        if (!keepStyle) c.styleId = deco::styles()[rng() % deco::styles().size()].id;
        c.intensity = 20 + static_cast<int>(rng() % 71);
        c.glow = base.glow && unit() < .8f;
        c.background = base.background && unit() < .7f;
        c.effects = base.effects && unit() < .8f;
        float s = score(c) + unit() * explore;
        if (s > bestScore) { bestScore = s; best = c; }
    }
    best.seed = seed;
    return best;
}

std::string Taste::save() const {
    std::ostringstream out;
    out << 1 << ' ' << m_samples;
    for (float w : m_weights) out << ' ' << w;
    return out.str();
}

void Taste::load(std::string const& data) {
    std::istringstream in(data);
    int version = 0, samples = 0;
    std::array<float, SIZE> weights {};
    if (!(in >> version >> samples) || version != 1 || samples < 0) return;
    for (float& w : weights) if (!(in >> w) || !std::isfinite(w)) return;
    m_weights = weights;
    m_samples = samples;
}

} // namespace ai
