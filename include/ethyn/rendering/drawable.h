#pragma once

#include <ethyn/ecs/module.h>

namespace ethyn
{
    class RenderPass;

    // Base of the engine modules a camera can draw.
    class Drawable : public Module
    {
    public:
        virtual bool isTransparent() const = 0;

        virtual void draw(RenderPass& pass) const = 0;
    };
}
