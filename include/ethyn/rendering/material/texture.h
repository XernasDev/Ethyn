#pragma once

#include <memory>
#include <string>

#include <ethyn/math/vector2.h>

namespace ethyn
{
    enum class TextureFilter
    {
        Pixelated,
        Smooth
    };

    // Lightweight handle: copies share the same image, freed along with the last of them.
    // Keep it as a member: loading in update() would read the file again every frame.
    class Texture
    {
    public:
        Texture() = default;

        static Texture load(const std::string& path, TextureFilter filter = TextureFilter::Pixelated);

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
