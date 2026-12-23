// Hoc so thich tu nut Giu / Bo (hoi quy logistic, luu ngay tren may).
#pragma once

#include <array>
#include <string>
#include "../core/Deco.hpp"

namespace ai {

class Taste {
public:
    static constexpr int SIZE = 28;

    float score(deco::Options const& o) const;          // 0..1: kha nang duoc giu
    void learn(deco::Options const& o, bool kept);
    // De xuat phong cach / muc do / hieu ung. Khong bat cai nguoi dung da tat.
    deco::Options suggest(deco::Options base, uint32_t seed, bool keepStyle) const;
    std::string save() const;
    void load(std::string const& data);                 // du lieu hong -> bo qua
    int samples() const { return m_samples; }

private:
    std::array<float, SIZE> m_weights {};
    int m_samples = 0;
};

} // namespace ai
