#pragma once

#include <raylib.h>

namespace ethyn
{
    // Keeps several samples per pixel, which smooths the edges once averaged into a render texture.
    class MultisampledFramebuffer
    {
    public:
        MultisampledFramebuffer(int width, int height);
        ~MultisampledFramebuffer();

        MultisampledFramebuffer(const MultisampledFramebuffer&) = delete;
        MultisampledFramebuffer& operator=(const MultisampledFramebuffer&) = delete;

        const RenderTexture2D& target() const { return target_; }   // To draw into, it has no texture to display

        void resolveInto(const RenderTexture2D& destination) const;   // Of the same size

    private:
        RenderTexture2D target_{};
        unsigned int colorBuffer_ = 0;
    };
}
