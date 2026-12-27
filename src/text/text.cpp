#include <ethyn/text/text.h>

#include <utility>

#include "rendering/matrices.h"
#include "rendering/render_pass.h"
#include "rendering/shader_access.h"
#include "text/constants.h"
#include "text/font_access.h"
#include "text/text_layout.h"

namespace ethyn
{
    namespace
    {
        class GlyphMaterial : public Material
        {
        public:
            GlyphMaterial(unsigned int atlasId, Color color)
                : Material(Shader::flat()), atlasId_(atlasId), color_(color)
            {
            }

            void apply(ShaderInputs& inputs) const override
            {
                ShaderAccess::setTexture(inputs, "baseTexture", atlasId_);
                inputs.set("baseColor", color_);
            }

        private:
            unsigned int atlasId_;
            Color color_;
        };
    }

    Text::Text(std::string content, float size, Color color, Font font)
        : color(color), content_(std::move(content)), size_(size), font_(std::move(font))
    {
    }

    void Text::setContent(std::string content)
    {
        if (content == content_) return;

        content_ = std::move(content);
        model_.reset();
    }

    void Text::setSize(float size)
    {
        size_ = size;
        model_.reset();
    }

    void Text::setFont(Font font)
    {
        font_ = std::move(font);
        model_.reset();
    }

    void Text::setAlignment(TextAlignment alignment)
    {
        alignment_ = alignment;
        model_.reset();
    }

    void Text::draw(RenderPass& pass) const
    {
        if (content_.empty() || size_ <= 0.0f) return;

        const Transform transform = renderTransform(actor());
        const float pixelsPerUnit = pass.pixelsPerUnit() * transform.scale.y;
        const float pixelSize = pixelsPerUnit > 0.0f ? size_ * pixelsPerUnit : defaultPixelSize;
        if (!model_ || pixelSize != modelPixelSize_) buildModel(pixelSize);

        const ::Font atlas = FontAccess::atlas(font_, pixelSize);
        pass.draw(*model_, GlyphMaterial(atlas.texture.id, color), transform);
    }

    void Text::buildModel(float pixelSize) const
    {
        const ::Font atlas = FontAccess::atlas(font_, pixelSize);
        Geometry geometry = layoutText(atlas, FontAccess::spacing(font_), content_, alignment_).geometry;

        const float unitsPerPixel = size_ / static_cast<float>(atlas.baseSize);
        for (Vector3& position : geometry.positions)
            position = position * unitsPerPixel;

        model_ = ModelAccess::fromGeometry(geometry);
        modelPixelSize_ = pixelSize;
    }
}
