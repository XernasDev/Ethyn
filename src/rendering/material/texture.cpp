#include <ethyn/rendering/material/texture.h>

#include <cmath>
#include <format>
#include <map>
#include <stdexcept>
#include <utility>

#include <raylib.h>
#include <rlgl.h>

#include "core/load_error.h"
#include "core/require_window.h"
#include "core/resource_cache.h"
#include "rendering/material/texture_access.h"

namespace ethyn
{
    struct Texture::Data
    {
        Data(const Texture2D& loadedTexture, const TextureOptions& options) : texture(loadedTexture), options(options) {}

        ~Data()
        {
            if (!IsWindowReady()) return;   // closing the window already freed it

            rlDrawRenderBatchActive();      // pending draws may still use this texture
            UnloadTexture(texture);
        }

        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        std::vector<Texture> copyAreas(const std::vector<Vector2>& corners, Vector2 areaSize) const;

        mutable Texture2D texture;         // Only a Render changes them
        mutable TextureOptions options;
    };

    namespace
    {
        int raylibFilter(const TextureOptions& options)
        {
            if (options.filter == TextureFilter::Pixelated) return TEXTURE_FILTER_POINT;
            return options.mipmaps ? TEXTURE_FILTER_TRILINEAR : TEXTURE_FILTER_BILINEAR;
        }

        void applyOptions(Texture2D& texture, const TextureOptions& options)
        {
            if (options.mipmaps) GenTextureMipmaps(&texture);
            SetTextureFilter(texture, raylibFilter(options));   // After the mipmaps, which it takes into account
            SetTextureWrap(texture, options.repeat ? TEXTURE_WRAP_REPEAT : TEXTURE_WRAP_CLAMP);
        }

        std::string describe(Vector2 size) { return std::format("{}x{}", size.x, size.y); }
    }

    std::expected<Texture, Error> Texture::load(const std::string& path, TextureFilter filter)
    {
        return load(path, TextureOptions{ .filter = filter });
    }

    std::expected<Texture, Error> Texture::load(const std::string& path, const TextureOptions& options)
    {
        requireWindow("Texture");

        static std::map<TextureOptions, ResourceCache<Data>> texturesByOptions;

        const auto data = texturesByOptions[options].get(path, [&] -> Loaded<Data>
        {
            Texture2D loaded = LoadTexture(path.c_str());
            if (loaded.id == 0)
                return loadError("ethyn::Texture: failed to load '" + path + "'");

            applyOptions(loaded, options);
            return std::make_shared<const Data>(loaded, options);
        });
        if (!data) return std::unexpected(data.error());

        Texture texture;
        texture.data_ = *data;
        return texture;
    }

    std::vector<Texture> Texture::Data::copyAreas(const std::vector<Vector2>& corners, Vector2 areaSize) const
    {
        const Image image = LoadImageFromTexture(texture);
        if (!IsImageValid(image))
            throw std::runtime_error("ethyn::Texture: the pixels of a compressed image cannot be read");

        std::vector<Texture> areas;
        for (const Vector2 corner : corners)
        {
            const Image area = ImageFromImage(image, { corner.x, corner.y, areaSize.x, areaSize.y });
            Texture2D copy = LoadTextureFromImage(area);
            UnloadImage(area);

            applyOptions(copy, options);
            areas.emplace_back().data_ = std::make_shared<const Data>(copy, options);
        }
        UnloadImage(image);
        return areas;
    }

    Texture Texture::crop(Vector2 corner, Vector2 size) const
    {
        const Vector2 end = corner + size;
        const bool isInside = corner.x >= 0.0f && corner.y >= 0.0f
                           && end.x <= static_cast<float>(width()) && end.y <= static_cast<float>(height());
        if (!isInside || size.x < 1.0f || size.y < 1.0f)
            throw std::invalid_argument(std::format("ethyn::Texture: cannot crop {} pixels at ({}, {}) in an image of {}",
                                                    describe(size), corner.x, corner.y, describe(this->size())));

        return data_->copyAreas({ corner }, size).front();
    }

    std::vector<Texture> Texture::split(Vector2 pieceSize) const
    {
        const bool fits = isLoaded() && pieceSize.x >= 1.0f && pieceSize.y >= 1.0f
                       && std::fmod(size().x, pieceSize.x) == 0.0f && std::fmod(size().y, pieceSize.y) == 0.0f;
        if (!fits)
            throw std::invalid_argument(std::format("ethyn::Texture: an image of {} does not split into pieces of {}",
                                                    describe(size()), describe(pieceSize)));

        std::vector<Vector2> corners;
        for (float y = 0.0f; y < size().y; y += pieceSize.y)
            for (float x = 0.0f; x < size().x; x += pieceSize.x)
                corners.push_back({ x, y });
        return data_->copyAreas(corners, pieceSize);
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

    Texture TextureAccess::fromRaylib(const Texture2D& image, const TextureOptions& options)
    {
        Texture2D configured = image;
        applyOptions(configured, options);

        Texture texture;
        texture.data_ = std::make_shared<const Texture::Data>(configured, options);
        return texture;
    }

    Texture TextureAccess::keepingAlive(std::shared_ptr<const void> owner, const Texture& texture)
    {
        Texture shared;
        shared.data_ = std::shared_ptr<const Texture::Data>(std::move(owner), texture.data_.get());
        return shared;
    }

    void TextureAccess::replaceImage(const Texture& texture, const Texture2D& image)
    {
        UnloadTexture(texture.data_->texture);
        texture.data_->texture = image;
        applyOptions(texture.data_->texture, texture.data_->options);
    }

    void TextureAccess::setFilter(const Texture& texture, TextureFilter filter)
    {
        texture.data_->options.filter = filter;
        applyOptions(texture.data_->texture, texture.data_->options);
    }
}
