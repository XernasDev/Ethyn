#pragma once

#include <string>
#include <unordered_map>
#include <utility>

#include <ethyn/math/vector2.h>
#include <ethyn/rendering/material/color.h>
#include <ethyn/rendering/material/texture.h>
#include <ethyn/rendering/shader.h>

namespace ethyn
{
    // Base of every material: derive from it to feed your own shader.
    class Material
    {
    public:
        explicit Material(Shader shader) : shader(std::move(shader)) {}
        virtual ~Material() = default;

        virtual void apply(ShaderInputs& inputs) const = 0;

        virtual bool isTransparent() const { return false; }   // Drawn last, from the farthest to the nearest

        virtual bool usesModelColors() const { return false; }   // Starts from the colors and textures of the model file

        Shader shader;
    };

    class ColorMaterial : public Material
    {
    public:
        explicit ColorMaterial(Color color, Shader shader = Shader::flat())
            : Material(std::move(shader)), color(color)
        {
        }

        void apply(ShaderInputs& inputs) const override { inputs.set("baseColor", color); }

        bool isTransparent() const override { return color.a < 255; }

        Color color;
    };

    class TextureMaterial : public Material
    {
    public:
        explicit TextureMaterial(Texture texture, Shader shader = Shader::flat())
            : Material(std::move(shader)), texture(std::move(texture))
        {
        }

        void apply(ShaderInputs& inputs) const override
        {
            inputs.set("baseTexture", texture);
            inputs.set("textureRepeat", repeat);
            inputs.set("baseColor", tint);
        }

        bool isTransparent() const override { return true; }

        Texture texture;
        Color   tint = colors::white;
        Vector2 repeat { 1.0f, 1.0f };   // Times the image fits in the shape, for a texture loaded with TextureOptions::repeat
    };

    // Your own shader and the values of its uniforms, without writing a material class.
    // Materials sharing a shader should give the same names: a missing one keeps the value sent by the last of them.
    class ShaderMaterial : public Material
    {
    public:
        explicit ShaderMaterial(Shader shader, std::unordered_map<std::string, ShaderValue> values = {});

        void set(const std::string& name, ShaderValue value);

        void apply(ShaderInputs& inputs) const override;

        bool isTransparent() const override { return transparent; }
        bool usesModelColors() const override { return true; }

        bool transparent = false;

    private:
        std::unordered_map<std::string, ShaderValue> values_;
    };
}
