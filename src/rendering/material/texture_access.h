#pragma once

#include <raylib.h>

#include <ethyn/rendering/material/texture.h>

namespace ethyn
{
    struct TextureAccess
    {
        static Texture2D raylibTexture(const Texture& texture);
    };

    inline Texture2D toRaylib(const Texture& texture) { return TextureAccess::raylibTexture(texture); }
}
