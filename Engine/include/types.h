#pragma once
#include <cstdint>

namespace Engine {

    //physics layers
    namespace Layer {
        constexpr uint64_t None = 0;
        constexpr uint64_t Default = 1ull << 0;
        constexpr uint64_t Border = 1ull << 1;
        constexpr uint64_t All = UINT64_MAX;
    }

    namespace Units {
        inline constexpr float pixelsPerMeter = 32.0f;
        inline constexpr float toPixels(float meters) { return meters * pixelsPerMeter; }
        inline constexpr float toMeters(float pixels) { return pixels / pixelsPerMeter; }
    }

    enum class BodyType { Static, Kinematic, Dynamic };

    struct Color {
        unsigned char r = 0;
        unsigned char g = 0;
        unsigned char b = 0;
        bool active = false;

        Color() = default;
        Color(unsigned char r, unsigned char g, unsigned char b)
            : r(r), g(g), b(b), active(true) {
        }
    };

    struct Vec2 {
        float x = 0.0f;
        float y = 0.0f;
    };
}