#pragma once

#include <raylib.h>

#include <ethyn/math/vector2.h>
#include <ethyn/math/vector3.h>
#include <ethyn/rendering/material/color.h>

namespace ethyn
{
    inline ::Vector2 toRaylib(Vector2 vector) { return { vector.x, vector.y }; }
    inline ::Vector3 toRaylib(Vector3 vector) { return { vector.x, vector.y, vector.z }; }
    inline ::Color toRaylib(Color color) { return { color.r, color.g, color.b, color.a }; }
}
