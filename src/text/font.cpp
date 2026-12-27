#include <ethyn/text/font.h>

#include <cmath>
#include <iterator>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include <raylib.h>

#include "core/load_error.h"
#include "core/require_window.h"
#include "core/resource_cache.h"
#include "text/constants.h"
#include "text/font_access.h"
#include "text/text_layout.h"

namespace ethyn
{
    namespace
    {
        // raylib reads out of bounds when the file is not a font.
        bool isFontFile(const std::vector<unsigned char>& file)
        {
            if (file.size() < 4) return false;

            const std::string signature(file.begin(), file.begin() + 4);
            return signature == std::string("\0\1\0\0", 4) || signature == "OTTO" || signature == "true";
        }

        std::vector<int> supportedCodepoints()
        {
            std::vector<int> codepoints;
            for (const auto& [first, last] : supportedCodepointRanges)
                for (int codepoint = first; codepoint <= last; ++codepoint)
                    codepoints.push_back(codepoint);
            return codepoints;
        }
    }

    struct Font::Data
    {
        explicit Data(std::vector<unsigned char> fontFile) : file(std::move(fontFile)) {}

        ~Data()
        {
            for (const auto& [pixelSize, atlas] : atlases)
            {
                UnloadFontData(atlas.glyphs, atlas.glyphCount);
                MemFree(atlas.recs);
                if (IsWindowReady()) UnloadTexture(atlas.texture);   // closing the window already freed it
            }
        }

        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        const ::Font& atlas(int pixelSize) const
        {
            if (const auto existing = atlases.find(pixelSize); existing != atlases.end())
                return existing->second;

            std::vector<int> codepoints = supportedCodepoints();
            ::Font font = LoadFontFromMemory(".ttf", file.data(), static_cast<int>(file.size()), pixelSize,
                                                   codepoints.data(), static_cast<int>(codepoints.size()));
            GenTextureMipmaps(&font.texture);
            SetTextureFilter(font.texture, TEXTURE_FILTER_TRILINEAR);
            return atlases.emplace(pixelSize, font).first->second;
        }

        std::vector<unsigned char> file;
        mutable std::map<int, ::Font> atlases;
    };

    std::expected<Font, Error> Font::load(const std::string& path)
    {
        requireWindow("Font");

        static ResourceCache<Data> fonts;

        const auto data = fonts.get(path, [&] -> Loaded<Data>
        {
            int byteCount = 0;
            unsigned char* bytes = LoadFileData(path.c_str(), &byteCount);
            if (!bytes)
                return loadError("ethyn::Font: failed to load '" + path + "'");

            std::vector<unsigned char> file(bytes, bytes + byteCount);
            UnloadFileData(bytes);

            if (!isFontFile(file))
                return loadError("ethyn::Font: '" + path + "' is not a TTF or OTF font");

            return std::make_shared<const Data>(std::move(file));
        });
        if (!data) return std::unexpected(data.error());

        Font font;
        font.data_ = *data;
        return font;
    }

    Vector2 Font::measure(const std::string& text, float size) const
    {
        const bool inPixels = size >= smallestExactSize;
        const ::Font atlas = FontAccess::atlas(*this, inPixels ? size : defaultPixelSize);
        const Vector2 pixels = layoutText(atlas, FontAccess::spacing(*this), text, TextAlignment::Left).size;

        const float scale = size / static_cast<float>(atlas.baseSize);
        return { pixels.x * scale, pixels.y * scale };
    }

    ::Font FontAccess::atlas(const Font& font, float pixelSize)
    {
        if (!font.data_) return GetFontDefault();

        const int largest = std::end(atlasSizes)[-1];
        const int rounded = static_cast<int>(std::lround(pixelSize));
        const bool isWhole = std::abs(pixelSize - static_cast<float>(rounded)) < 0.01f;
        if (isWhole && rounded >= smallestExactSize && rounded <= largest) return font.data_->atlas(rounded);

        for (const int size : atlasSizes)
            if (static_cast<float>(size) >= pixelSize) return font.data_->atlas(size);
        return font.data_->atlas(largest);
    }

    float FontAccess::spacing(const Font& font)
    {
        return font.data_ ? 0.0f : 1.0f;   // the built-in glyphs touch each other otherwise
    }
}
