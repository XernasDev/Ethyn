#pragma once

#include <cmath>
#include <numbers>

#include <ethyn/math/quaternion.h>
#include <ethyn/math/vector3.h>

namespace ethyn
{
    constexpr float radians(float degrees) { return degrees * std::numbers::pi_v<float> / 180.0f; }
    constexpr float degrees(float radians) { return radians * 180.0f / std::numbers::pi_v<float>; }

    constexpr float dot(Vector3 a, Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

    constexpr Vector3 cross(Vector3 a, Vector3 b)
    {
        return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
    }

    inline float length(Vector3 v) { return std::sqrt(dot(v, v)); }

    inline Vector3 normalized(Vector3 v)
    {
        const float norm = length(v);
        return norm > 0.0f ? v * (1.0f / norm) : Vector3{};
    }

    constexpr Vector3 horizontal(Vector3 v) { return { v.x, 0.0f, v.z }; }

    inline Quaternion normalized(Quaternion q)
    {
        const float norm = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
        if (norm == 0.0f) return {};
        return { q.x / norm, q.y / norm, q.z / norm, q.w / norm };
    }

    constexpr Quaternion conjugate(Quaternion q) { return { -q.x, -q.y, -q.z, q.w }; }

    constexpr Vector3 rotate(Vector3 v, Quaternion rotation)
    {
        const Vector3 axis { rotation.x, rotation.y, rotation.z };
        const Vector3 twist = cross(axis, v) * 2.0f;
        return v + twist * rotation.w + cross(axis, twist);
    }
}
