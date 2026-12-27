#include "text/text_layout.h"

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

#include "text/constants.h"

namespace ethyn
{
    namespace
    {
        struct Line
        {
            std::vector<int> glyphs;   // Indices in the atlas
            float width = 0.0f;
        };

        float advance(const ::Font& atlas, int glyph)
        {
            const int advanceX = atlas.glyphs[glyph].advanceX;
            return advanceX != 0 ? static_cast<float>(advanceX) : atlas.recs[glyph].width;
        }

        std::vector<Line> splitLines(const ::Font& atlas, float spacing, const std::string& text)
        {
            std::vector<Line> lines(1);
            for (const char* next = text.c_str(); *next != '\0';)
            {
                int byteCount = 0;
                const int codepoint = GetCodepointNext(next, &byteCount);
                next += byteCount;

                if (codepoint == '\n')
                {
                    lines.emplace_back();
                    continue;
                }

                Line& line = lines.back();
                const int glyph = GetGlyphIndex(atlas, codepoint);
                if (!line.glyphs.empty()) line.width += spacing;
                line.width += advance(atlas, glyph);
                line.glyphs.push_back(glyph);
            }
            return lines;
        }

        // Whole pixels, or the glyphs would be blurred.
        float lineStart(float width, TextAlignment alignment)
        {
            switch (alignment)
            {
                case TextAlignment::Left:   return 0.0f;
                case TextAlignment::Center: return -std::round(width * 0.5f);
                case TextAlignment::Right:  return -std::round(width);
            }
            std::unreachable();
        }

        void addGlyph(Geometry& geometry, const ::Font& atlas, int glyph, Vector2 pen)
        {
            const float padding = static_cast<float>(atlas.glyphPadding);
            const GlyphInfo& info = atlas.glyphs[glyph];
            const Rectangle& area = atlas.recs[glyph];

            const float left   = pen.x + static_cast<float>(info.offsetX) - padding;
            const float top    = pen.y - static_cast<float>(info.offsetY) + padding;
            const float right  = left + area.width + 2.0f * padding;
            const float bottom = top - area.height - 2.0f * padding;

            const float textureWidth  = static_cast<float>(atlas.texture.width);
            const float textureHeight = static_cast<float>(atlas.texture.height);
            const float uvLeft   = (area.x - padding) / textureWidth;
            const float uvTop    = (area.y - padding) / textureHeight;
            const float uvRight  = (area.x + area.width + padding) / textureWidth;
            const float uvBottom = (area.y + area.height + padding) / textureHeight;

            const auto first = static_cast<unsigned short>(geometry.positions.size());
            geometry.positions.insert(geometry.positions.end(), { { left, bottom, 0.0f }, { right, bottom, 0.0f },
                                                                  { right, top, 0.0f }, { left, top, 0.0f } });
            geometry.uvs.insert(geometry.uvs.end(), { { uvLeft, uvBottom }, { uvRight, uvBottom },
                                                      { uvRight, uvTop }, { uvLeft, uvTop } });
            geometry.normals.insert(geometry.normals.end(), 4, { 0.0f, 0.0f, 1.0f });
            for (const int corner : { 0, 1, 2, 0, 2, 3 })
                geometry.indices.push_back(static_cast<unsigned short>(first + corner));
        }
    }

    TextLayout layoutText(const ::Font& atlas, float spacing, const std::string& text, TextAlignment alignment)
    {
        const std::vector<Line> lines = splitLines(atlas, spacing, text);
        const float fontSize = static_cast<float>(atlas.baseSize);
        const float lineStep = std::round(fontSize * lineHeight);

        TextLayout layout;
        layout.size.y = fontSize + lineStep * static_cast<float>(lines.size() - 1);

        float top = std::round(layout.size.y * 0.5f);
        for (const Line& line : lines)
        {
            layout.size.x = std::max(layout.size.x, line.width);

            float x = lineStart(line.width, alignment);
            for (const int glyph : line.glyphs)
            {
                addGlyph(layout.geometry, atlas, glyph, { x, top });
                x += advance(atlas, glyph) + spacing;
            }
            top -= lineStep;
        }
        return layout;
    }
}
