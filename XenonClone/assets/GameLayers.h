#pragma once
#include <cstdint>

namespace GameLayer {
    constexpr uint64_t Player = 1ull << 2;
    constexpr uint64_t Enemy = 1ull << 3;
    constexpr uint64_t Projectile = 1ull << 4;
}