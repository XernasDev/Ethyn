#pragma once

#include <cmath>

namespace ethyn
{
    struct Vector2
    {
        float x = 0.0f;
        float y = 0.0f;
    };

    constexpr Vector2 operator+(Vector2 a, Vector2 b) { return { a.x + b.x, a.y + b.y }; }
    constexpr Vector2 operator-(Vector2 a, Vector2 b) { return { a.x - b.x, a.y - b.y }; }
    constexpr Vector2 operator-(Vector2 v) { return { -v.x, -v.y }; }
    constexpr Vector2 operator*(Vector2 v, float factor) { return { v.x * factor, v.y * factor }; }

    constexpr float dot(Vector2 a, Vector2 b) { return a.x * b.x + a.y * b.y; }

    inline float length(Vector2 v) { return std::sqrt(dot(v, v)); }

    // Same direction with a length of 1, a zero vector stays zero.
    inline Vector2 normalized(Vector2 v)
    {
        const float norm = length(v);
        return norm > 0.0f ? v * (1.0f / norm) : Vector2{};
    }
}
