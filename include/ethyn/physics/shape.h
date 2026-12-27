#pragma once

#include <variant>

#include <ethyn/math/vector3.h>

namespace ethyn
{
    struct Box
    {
        Vector3 size { 1.0f, 1.0f, 1.0f };
    };

    struct Sphere
    {
        float radius = 0.5f;
    };

    struct Capsule
    {
        float height = 2.0f;   // Total height, rounded ends included
        float radius = 0.5f;
    };

    using Shape = std::variant<Box, Sphere, Capsule>;
}
