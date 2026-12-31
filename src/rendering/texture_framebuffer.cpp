#include "rendering/texture_framebuffer.h"

#include <stdexcept>

#include <rlgl.h>

#include "rendering/material/texture_access.h"

namespace ethyn
{
    namespace
    {
        RenderTexture2D createTarget(int width, int height)
        {
            if (width <= 0 || height <= 0)
                throw std::invalid_argument("ethyn::Render: the resolution must be positive");

            const RenderTexture2D target = LoadRenderTexture(width, height);
            if (target.id == 0)
                throw std::runtime_error("ethyn::Render: failed to create the render texture");
            return target;
        }
    }

    TextureFramebuffer::TextureFramebuffer(int width, int height, TextureFilter filter)
        : target_(createTarget(width, height)),
          texture_(TextureAccess::fromRaylib(target_.texture, TextureOptions{ .filter = filter }))
    {
    }

    TextureFramebuffer::~TextureFramebuffer()
    {
        if (!IsWindowReady()) return;   // closing the window already freed it

        rlUnloadFramebuffer(target_.id);   // Also deletes its depth buffer, but not the texture
    }

    void TextureFramebuffer::resize(int width, int height)
    {
        const RenderTexture2D fresh = createTarget(width, height);

        rlUnloadFramebuffer(target_.id);   // Only after the new one succeeded
        target_ = fresh;
        TextureAccess::replaceImage(texture_, fresh.texture);
    }

    void TextureFramebuffer::setFilter(TextureFilter filter)
    {
        TextureAccess::setFilter(texture_, filter);
    }
}
