#include <ethyn/rendering/material/texture.h>

#include <stdexcept>

#include <raylib.h>
#include <rlgl.h>

#include "core/require_window.h"
#include "core/resource_cache.h"
#include "rendering/material/texture_access.h"

namespace ethyn
{
    struct Texture::Data
    {
        explicit Data(const Texture2D& loadedTexture) : texture(loadedTexture) {}

        ~Data()
        {
            if (!IsWindowReady()) return;   // closing the window already freed it

            rlDrawRenderBatchActive();      // pending draws may still use this texture
            UnloadTexture(texture);
        }

        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        Texture2D texture;
    };

    Texture Texture::load(const std::string& path, TextureFilter filter)
    {
        requireWindow("Texture");

        static ResourceCache<Data> pixelatedTextures;
        static ResourceCache<Data> smoothTextures;

        const bool smooth = filter == TextureFilter::Smooth;

        Texture texture;
        texture.data_ = (smooth ? smoothTextures : pixelatedTextures).get(path, [&]
        {
            const Texture2D loaded = LoadTexture(path.c_str());
            if (loaded.id == 0)
                throw std::runtime_error("ethyn::Texture: failed to load '" + path + "'");

            SetTextureFilter(loaded, smooth ? TEXTURE_FILTER_BILINEAR : TEXTURE_FILTER_POINT);
            SetTextureWrap(loaded, TEXTURE_WRAP_CLAMP);
            return std::make_shared<const Data>(loaded);
        });
        return texture;
    }

    int Texture::width() const { return data_ ? data_->texture.width : 0; }
    int Texture::height() const { return data_ ? data_->texture.height : 0; }

    Vector2 Texture::size() const
    {
        return { static_cast<float>(width()), static_cast<float>(height()) };
    }

    Texture2D TextureAccess::raylibTexture(const Texture& texture)
    {
        return texture.data_ ? texture.data_->texture : Texture2D{};
    }
}
