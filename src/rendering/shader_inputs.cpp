#include <ethyn/rendering/shader.h>

#include <raylib.h>
#include <rlgl.h>

#include "core/raylib_conversions.h"
#include "rendering/material/texture_access.h"
#include "rendering/shader_access.h"

namespace ethyn
{
    void ShaderInputs::set(const std::string& name, float value)
    {
        ShaderAccess::setValue(shader_, name, &value, SHADER_UNIFORM_FLOAT);
    }

    void ShaderInputs::set(const std::string& name, Vector2 value)
    {
        ShaderAccess::setValue(shader_, name, &value, SHADER_UNIFORM_VEC2);
    }

    void ShaderInputs::set(const std::string& name, Vector3 value)
    {
        ShaderAccess::setValue(shader_, name, &value, SHADER_UNIFORM_VEC3);
    }

    void ShaderInputs::set(const std::string& name, Color value)
    {
        const ::Vector4 normalized = ColorNormalize(toRaylib(value));
        ShaderAccess::setValue(shader_, name, &normalized, SHADER_UNIFORM_VEC4);
    }

    void ShaderInputs::set(const std::string& name, const Texture& value)
    {
        ShaderAccess::setTexture(*this, name, value.isLoaded() ? toRaylib(value).id : rlGetTextureIdDefault());
    }
}
