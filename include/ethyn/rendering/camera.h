#pragma once

#include <ethyn/ecs/module.h>
#include <ethyn/math/vector2.h>
#include <ethyn/math/vector3.h>

namespace ethyn
{
    struct Projection
    {
        enum class Type
        {
            Perspective,
            Orthographic,
            Screen
        };

        static Projection perspective(float fieldOfView) { return { Type::Perspective, fieldOfView }; }
        static Projection orthographic(float visibleHeight) { return { Type::Orthographic, visibleHeight }; }
        static Projection screen() { return { Type::Screen, 0.0f }; }   // Pixels, from the top-left corner

        Type  type = Type::Perspective;
        float size = 60.0f;
    };

    // Draws the actors of its layer, looking towards -Z. Layers are drawn in ascending order.
    class Camera : public Module
    {
    public:
        explicit Camera(Projection projection, int layer = 0);

        Vector2 toScreen(Vector3 worldPoint) const;
        Vector3 toWorld(Vector2 screenPoint, float distance = 0.0f) const;   // See Render::toLocal for the mouse

        Projection projection;
        int layer;
    };
}
