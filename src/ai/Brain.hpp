// Mang no-ron nho chay ngay trong mod (khong API, khong mang). Thuan C++.
#pragma once

#include <string>
#include "../core/Deco.hpp"

namespace ai {
    // Ket qua cua luat tu khoa, mang no-ron dien them phan luat khong nhan ra.
    deco::PromptResult understand(std::string const& prompt);
    // Phong cach mang doan va do tin cay 0..1 (rong neu khong doan duoc).
    std::pair<std::string, float> guessStyle(std::string const& prompt);
}
