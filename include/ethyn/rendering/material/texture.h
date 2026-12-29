#pragma once

#include <compare>
#include <expected>
#include <memory>
#include <string>
#include <vector>

#include <ethyn/core/error.h>
#include <ethyn/math/vector2.h>

namespace ethyn
{
    enum class TextureFilter
    {
        Pixelated,
        Smooth
    };

    struct TextureOptions
    {
        TextureFilter filter = TextureFilter::Pixelated;
        bool repeat  = false;   // Starts again past its edges, instead of stretching them
        bool mipmaps = false;   // Smaller copies used from a distance, against flickering. Takes a third more memory

        auto operator<=>(const TextureOptions&) const = default;
    };

    // Lightweight handle: copies share the same image, freed along with the last of them.
    // Keep it as a member: loading in update() would read the file again every frame.
    class Texture
    {
    public:
        Texture() = default;

        static std::expected<Texture, Error> load(const std::string& path, const TextureOptions& options = {});
        static std::expected<Texture, Error> load(const std::string& path, TextureFilter filter);

        // Pieces of an image that holds several of them, in pixels from its top left corner.
        // Each one is a texture of its own, with the options of this one: keep them, like the result of load().
        Texture crop(Vector2 corner, Vector2 size) const;
        std::vector<Texture> split(Vector2 pieceSize) const;   // The whole image, row by row from the top left

        bool isLoaded() const { return data_ != nullptr; }

        int width() const;
        int height() const;
        Vector2 size() const;

    private:
        friend struct TextureAccess;
        struct Data;

        std::shared_ptr<const Data> data_;
    };
}
