#pragma once

#include <ethyn/ecs/module.h>
#include <ethyn/rendering/material/color.h>

namespace ethyn
{
    // Lights every layer from the position of its actor, on materials using Shader::lit().
    class LightSource : public Module
    {
    public:
        explicit LightSource(Color color = colors::white, float intensity = 1.0f)
            : color(color), intensity(intensity)
        {
        }

        Color color;
        float intensity;
    };
}
