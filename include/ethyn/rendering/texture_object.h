#pragma once

#include <string>

#include <ethyn/core/surface_object.h>
#include <ethyn/rendering/material/texture.h>

namespace ethyn
{
    class TextureObject : public SurfaceObject
    {
    public:
        explicit TextureObject(const std::string& path);
        explicit TextureObject(Texture texture);

        const Texture& texture() const { return texture_; }

        void draw() const override;

    private:
        Texture texture_;
    };
}
