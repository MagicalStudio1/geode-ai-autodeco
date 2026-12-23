#include "Brain.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <sstream>
#include <vector>

namespace ai {
namespace {

#include "Weights.inc"

struct Head { int index = 0; float confidence = 0; };   // index 0 = khong nhac den
using Heads = std::array<Head, 5>;                      // style, mau, muc do, glow, co

uint32_t fnv(std::string const& s) {
    uint32_t h = 2166136261u;
    for (unsigned char c : s) h = (h ^ c) * 16777619u;
    return h;
}

// Phai giong features() trong tools/train_brain.py.
Heads run(std::string const& prompt) {
    Heads heads;
    std::istringstream in(deco::normalizePrompt(prompt));
    std::array<float, BRAIN_DIM> x {};
    std::string word, previous;
    int words = 0;
    while (words < 64 && in >> word) {
        auto add = [&](std::string const& g) { x[fnv(g) % BRAIN_DIM] += 1.f; };
        add("w:" + word);
        if (words) add("b:" + previous + " " + word);
        std::string p = "^" + word + "$";
        for (size_t i = 0; i + 3 <= p.size(); ++i) add(p.substr(i, 3));
        previous = word;
        ++words;
    }
    if (!words) return heads;

    float norm = 0;
    for (float v : x) norm += v * v;
    norm = std::sqrt(norm);

    std::array<float, BRAIN_HID> hidden;
    for (int j = 0; j < BRAIN_HID; ++j) hidden[j] = B1[j] * B1_SCALE;
    for (int i = 0; i < BRAIN_DIM; ++i) {
        if (x[i] == 0.f) continue;
        for (int j = 0; j < BRAIN_HID; ++j) hidden[j] += x[i] / norm * W1[i * BRAIN_HID + j] * W1_SCALE;
    }
    for (float& v : hidden) v = std::max(v, 0.f);

    std::array<float, BRAIN_OUT> out;
    for (int k = 0; k < BRAIN_OUT; ++k) {
        out[k] = B2[k] * B2_SCALE;
        for (int j = 0; j < BRAIN_HID; ++j) out[k] += hidden[j] * W2[j * BRAIN_OUT + k] * W2_SCALE;
    }

    int const sizes[5] = { 21, 10, 3, 3, 2 };
    int offset = 0;
    for (int h = 0; h < 5; ++h) {
        int best = 0;
        for (int i = 1; i < sizes[h]; ++i) if (out[offset + i] > out[offset + best]) best = i;
        float sum = 0;
        for (int i = 0; i < sizes[h]; ++i) sum += std::exp(out[offset + i] - out[offset + best]);
        heads[h] = { best, 1.f / sum };
        offset += sizes[h];
    }
    return heads;
}

} // namespace

std::pair<std::string, float> guessStyle(std::string const& prompt) {
    auto h = run(prompt)[0];
    if (!h.index) return { "", h.confidence };
    return { deco::styles()[h.index - 1].id, h.confidence };
}

deco::PromptResult understand(std::string const& prompt) {
    auto r = deco::parsePrompt(prompt);
    auto h = run(prompt);
    static deco::Color const colors[] = {
        {85,235,115}, {50,140,255}, {70,235,255}, {255,60,35}, {255,210,65},
        {185,95,255}, {255,120,205}, {255,140,40}, {245,245,250},
    };
    auto sure = [&](int i, float min) { return h[i].index && h[i].confidence >= min; };

    if (r.styleId.empty() && sure(0, .6f)) r.styleId = deco::styles()[h[0].index - 1].id;
    if (!r.hasColor && sure(1, .85f)) { r.hasColor = true; r.color = colors[h[1].index - 1]; }
    if (r.intensityMul == 1.f && sure(2, .85f)) r.intensityMul = h[2].index == 1 ? .55f : 1.45f;
    if (r.glowMul == 1.f && sure(3, .85f)) r.glowMul = h[3].index == 1 ? .6f : 1.4f;
    if (r.scaleMul == 1.f && sure(4, .85f)) r.scaleMul = 1.3f;
    return r;
}

} // namespace ai
