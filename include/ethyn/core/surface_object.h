#pragma once

#include <functional>

#include <ethyn/math/vector2.h>
#include <ethyn/rendering/material/color.h>

namespace ethyn
{
    class SurfaceObject
    {
    public:
        SurfaceObject() = default;
        virtual ~SurfaceObject() = default;

        SurfaceObject(const SurfaceObject&) = delete;
        SurfaceObject& operator=(const SurfaceObject&) = delete;

        virtual void fixedUpdate(float) {}

        virtual void update(float) {}

        virtual void render() {}

        virtual void draw() const = 0;

        Vector2 position {0.0f, 0.0f};
        Vector2 size {0.0f, 0.0f};
        std::function<void(int width, int height)> onResize;
        Color tint = colors::white;
        bool visible = true;
    };
}
