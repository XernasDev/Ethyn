#pragma once

#include <cmath>
#include <numbers>

#include <ethyn/math/quaternion.h>
#include <ethyn/math/vector3.h>

namespace ethyn
{
    constexpr float radians(float degrees) { return degrees * std::numbers::pi_v<float> / 180.0f; }
    constexpr float degrees(float radians) { return radians * 180.0f / std::numbers::pi_v<float>; }

    constexpr bool isSame(Vector3 a, Vector3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
    constexpr bool isSame(Quaternion a, Quaternion b) { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; }

    constexpr Vector3 horizontal(Vector3 v) { return { v.x, 0.0f, v.z }; }

    inline Quaternion normalized(Quaternion q)
    {
        const float norm = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
        if (norm == 0.0f) return {};
        return { q.x / norm, q.y / norm, q.z / norm, q.w / norm };
    }

    constexpr Vector3 interpolate(Vector3 from, Vector3 to, float fraction) { return from + (to - from) * fraction; }

    // Takes the shortest way around.
    inline Quaternion interpolate(Quaternion from, Quaternion to, float fraction)
    {
        const float alignment = from.x * to.x + from.y * to.y + from.z * to.z + from.w * to.w;
        const float start = 1.0f - fraction;
        const float end   = alignment < 0.0f ? -fraction : fraction;
        return normalized(Quaternion{ from.x * start + to.x * end, from.y * start + to.y * end,
                                      from.z * start + to.z * end, from.w * start + to.w * end });
    }

    constexpr Quaternion conjugate(Quaternion q) { return { -q.x, -q.y, -q.z, q.w }; }

    constexpr Vector3 rotate(Vector3 v, Quaternion rotation)
    {
        const Vector3 axis { rotation.x, rotation.y, rotation.z };
        const Vector3 twist = cross(axis, v) * 2.0f;
        return v + twist * rotation.w + cross(axis, twist);
    }
}
