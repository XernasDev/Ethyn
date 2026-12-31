#pragma once

#include <expected>
#include <memory>
#include <string>

#include <raylib.h>

#include <ethyn/rendering/shader.h>

namespace ethyn
{
    struct ShaderAccess
    {
        static const ::Shader& raylibShader(const Shader& shader);
        static std::expected<Shader, Error> compile(const std::string& vertexCode, const std::string& fragmentCode, const std::string& name);
        static Shader straightAlpha();
        static Shader builtIn(std::weak_ptr<const Shader::Data>& cache, const char* fragmentCode, const std::string& name);

        static void warnIfUnused(const Shader& shader, const std::string& name);
        static ShaderInputs defaultInputs(const Shader& shader);
        static void setValue(const Shader& shader, const std::string& name, const void* value, int type, int count = 1);
        static void setTexture(ShaderInputs& inputs, const std::string& name, unsigned int textureId);
    };

    inline const ::Shader& toRaylib(const Shader& shader) { return ShaderAccess::raylibShader(shader); }
}
