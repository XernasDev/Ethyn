#pragma once

#include <ethyn/rendering/material/material.h>
#include <ethyn/rendering/model.h>

#include "rendering/texture_framebuffer.h"

namespace ethyn
{
    // Redraws a whole image through the shader of a material.
    class ImagePass
    {
    public:
        void draw(const Texture& image, const Material& material, const TextureFramebuffer& destination) const;

    private:
        Model screen_ = Model::rectangle(2.0f, 2.0f);   // Covers the destination, whose coordinates go from -1 to 1
    };
}
