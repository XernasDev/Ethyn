#pragma once

#include <cmath>

namespace ethyn
{
    // World space: one unit is one meter, Y points up, right-handed.
    struct Vector3
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
    };

    constexpr Vector3 operator+(Vector3 a, Vector3 b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
    constexpr Vector3 operator-(Vector3 a, Vector3 b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
    constexpr Vector3 operator-(Vector3 v) { return { -v.x, -v.y, -v.z }; }
    constexpr Vector3 operator*(Vector3 v, float factor) { return { v.x * factor, v.y * factor, v.z * factor }; }

    constexpr float dot(Vector3 a, Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

    constexpr Vector3 cross(Vector3 a, Vector3 b)
    {
        return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
    }

    inline float length(Vector3 v) { return std::sqrt(dot(v, v)); }

    // Same direction with a length of 1, a zero vector stays zero.
    inline Vector3 normalized(Vector3 v)
    {
        const float norm = length(v);
        return norm > 0.0f ? v * (1.0f / norm) : Vector3{};
    }
}
