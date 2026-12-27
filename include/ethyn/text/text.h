#pragma once

#include <optional>
#include <string>

#include <ethyn/math/vector2.h>
#include <ethyn/rendering/drawable.h>
#include <ethyn/rendering/material/color.h>
#include <ethyn/rendering/model.h>
#include <ethyn/text/font.h>

namespace ethyn
{
    enum class TextAlignment
    {
        Left,
        Center,
        Right
    };

    class Text : public Drawable
    {
    public:
        Text(std::string content, float size, Color color = colors::black, Font font = {});

        void setContent(std::string content);
        void setSize(float size);
        void setFont(Font font);
        void setAlignment(TextAlignment alignment);   // Side of the text placed on the actor, centered by default

        const std::string& content() const { return content_; }
        float size() const { return size_; }
        Vector2 bounds() const { return font_.measure(content_, size_); }

        bool isTransparent() const override { return true; }

        void draw(RenderPass& pass) const override;

        Color color;

    private:
        void buildModel(float pixelSize) const;

        std::string content_;
        float size_;
        Font font_;
        TextAlignment alignment_ = TextAlignment::Center;

        mutable std::optional<Model> model_;   // Rebuilt when the text or its size on screen changes
        mutable float modelPixelSize_ = 0.0f;
    };
}
