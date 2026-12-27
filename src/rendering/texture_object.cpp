#include <ethyn/rendering/texture_object.h>

#include <utility>

#include "core/raylib_conversions.h"
#include "rendering/material/texture_access.h"

namespace ethyn
{
    TextureObject::TextureObject(const std::string& path)
        : TextureObject(Texture::load(path))
    {
    }

    TextureObject::TextureObject(Texture texture)
        : texture_(std::move(texture))
    {
        size = texture_.size();
    }

    void TextureObject::draw() const
    {
        const Rectangle source{ 0.0f, 0.0f, texture_.size().x, texture_.size().y };
        const Rectangle destination{ position.x, position.y, size.x, size.y };

        DrawTexturePro(toRaylib(texture_), source, destination, ::Vector2{ 0.0f, 0.0f }, 0.0f, toRaylib(tint));
    }
}
