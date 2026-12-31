#pragma once

#include <raylib.h>

#include <ethyn/rendering/material/texture.h>

namespace ethyn
{
    // Draws into a texture that materials can display.
    class TextureFramebuffer
    {
    public:
        TextureFramebuffer(int width, int height, TextureFilter filter);
        ~TextureFramebuffer();

        TextureFramebuffer(const TextureFramebuffer&) = delete;
        TextureFramebuffer& operator=(const TextureFramebuffer&) = delete;

        void resize(int width, int height);
        void setFilter(TextureFilter filter);

        const RenderTexture2D& target() const { return target_; }
        const Texture& texture() const { return texture_; }   // The same one after a resize

    private:
        RenderTexture2D target_{};
        Texture texture_;
    };
}
