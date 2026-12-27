#pragma once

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
}
