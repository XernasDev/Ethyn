#pragma once

#include <memory>

#include <raylib.h>

#include <ethyn/rendering/material/texture.h>

namespace ethyn
{
    struct TextureAccess
    {
        static Texture2D raylibTexture(const Texture& texture);
        static Texture fromRaylib(const Texture2D& image, const TextureOptions& options);
        static Texture keepingAlive(std::shared_ptr<const void> owner, const Texture& texture);

        // Seen by all the handles sharing the texture.
        static void replaceImage(const Texture& texture, const Texture2D& image);
        static void setFilter(const Texture& texture, TextureFilter filter);
    };

    inline Texture2D toRaylib(const Texture& texture) { return TextureAccess::raylibTexture(texture); }
}
