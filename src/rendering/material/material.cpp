#include <ethyn/rendering/material/material.h>

#include "rendering/shader_access.h"

namespace ethyn
{
    ShaderMaterial::ShaderMaterial(Shader shader, std::unordered_map<std::string, ShaderValue> values)
        : Material(std::move(shader)), values_(std::move(values))
    {
        for (const auto& [name, value] : values_)
            ShaderAccess::warnIfUnused(this->shader, name);
    }

    void ShaderMaterial::set(const std::string& name, ShaderValue value)
    {
        const auto [entry, isNew] = values_.insert_or_assign(name, std::move(value));
        if (isNew) ShaderAccess::warnIfUnused(shader, name);
    }

    void ShaderMaterial::apply(ShaderInputs& inputs) const
    {
        for (const auto& [name, value] : values_)
            std::visit([&](const auto& content) { inputs.set(name, content); }, value);
    }
}
