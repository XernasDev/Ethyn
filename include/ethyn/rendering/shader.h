#pragma once

#include <expected>
#include <memory>
#include <string>
#include <variant>

#include <ethyn/core/error.h>
#include <ethyn/math/vector2.h>
#include <ethyn/math/vector3.h>
#include <ethyn/rendering/material/color.h>
#include <ethyn/rendering/material/texture.h>

namespace ethyn
{
    // Lightweight handle, like Texture. A shader file is GLSL holding its own uniforms and functions, and main().
    // The engine declares these ones, so the file must not, nor the #version:
    //
    // Fragment shader:
    //   in       worldPosition, normal (vec3), uv (vec2)
    //   uniform  baseColor (vec4), baseTexture (sampler2D)
    //   uniform  ambientLight (float), lightCount (int), lightPositions, lightColors (vec3[16])
    //   out      outColor (vec4)
    //
    // Vertex shader, optional. It must write all of its outputs and gl_Position, which placeVertex() does from the space of the model:
    //   in       vertexPosition, vertexNormal (vec3), vertexUv (vec2)
    //   uniform  model, modelViewProjection, normalMatrix (mat4)
    //   uniform  textureRepeat (vec2)
    //   out      worldPosition, normal (vec3), uv (vec2)
    //   function void placeVertex(vec3 position, vec3 normal)
    class Shader
    {
    public:
        static Shader flat();
        static Shader lit();
        static std::expected<Shader, Error> load(const std::string& path);

        std::expected<Shader, Error> withVertex(const std::string& path) const;   // The same colors on moved vertices

    private:
        Shader() = default;

        friend struct ShaderAccess;
        struct Data;

        std::shared_ptr<const Data> data_;
    };

    // What a uniform can receive: float (or bool), vec2, vec3, vec4 for a color, sampler2D for a texture.
    using ShaderValue = std::variant<float, Vector2, Vector3, Color, Texture>;

    // Values a material sends to its shader. Names the shader does not use are ignored.
    class ShaderInputs
    {
    public:
        void set(const std::string& name, float value);
        void set(const std::string& name, Vector2 value);
        void set(const std::string& name, Vector3 value);
        void set(const std::string& name, Color value);
        void set(const std::string& name, const Texture& value);

    private:
        friend struct ShaderAccess;

        explicit ShaderInputs(const Shader& shader) : shader_(shader) {}

        const Shader& shader_;
        int nextTextureSlot_ = 0;
    };
}
