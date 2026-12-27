#include <ethyn/rendering/shader.h>

#include <stdexcept>
#include <unordered_map>
#include <utility>

#include <raylib.h>
#include <rlgl.h>

#include "core/require_window.h"
#include "core/resource_cache.h"
#include "rendering/shader_access.h"
#include "rendering/shaders/shader_sources.h"

namespace ethyn
{
    struct Shader::Data
    {
        Data(const ::Shader& loadedShader, std::string shaderName, std::string code)
            : shader(loadedShader), name(std::move(shaderName)), fragmentCode(std::move(code))
        {
        }

        ~Data()
        {
            if (IsWindowReady()) UnloadShader(shader);   // closing the window already freed it
        }

        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        int location(const std::string& name) const
        {
            const auto [entry, isNew] = locations.try_emplace(name, -1);
            if (isNew) entry->second = GetShaderLocation(shader, name.c_str());
            return entry->second;
        }

        ::Shader shader;
        std::string name;
        std::string fragmentCode;
        mutable std::unordered_map<std::string, int> locations;
    };

    namespace
    {
        std::string readCode(const std::string& path)
        {
            char* text = FileExists(path.c_str()) ? LoadFileText(path.c_str()) : nullptr;
            if (!text)
                throw std::runtime_error("ethyn::Shader: failed to load '" + path + "'");

            const std::string code = text;
            UnloadFileText(text);
            return code;
        }
    }

    const ::Shader& ShaderAccess::raylibShader(const Shader& shader)
    {
        return shader.data_->shader;
    }

    Shader ShaderAccess::compile(const std::string& vertexCode, const std::string& fragmentCode, const std::string& name)
    {
        requireWindow("Shader");

        const ::Shader compiled = LoadShaderFromMemory((shaders::vertexHeader + vertexCode).c_str(), (shaders::fragmentHeader + fragmentCode).c_str());
        if (compiled.id == 0 || compiled.id == rlGetShaderIdDefault())
            throw std::runtime_error("ethyn::Shader: failed to compile '" + name + "'");

        compiled.locs[SHADER_LOC_MATRIX_MVP]    = GetShaderLocation(compiled, "modelViewProjection");
        compiled.locs[SHADER_LOC_MATRIX_MODEL]  = GetShaderLocation(compiled, "model");
        compiled.locs[SHADER_LOC_MATRIX_NORMAL] = GetShaderLocation(compiled, "normalMatrix");

        Shader shader;
        shader.data_ = std::make_shared<const Shader::Data>(compiled, name, fragmentCode);
        return shader;
    }

    void ShaderAccess::warnIfUnused(const Shader& shader, const std::string& name)
    {
        if (shader.data_->location(name) < 0)
            TraceLog(LOG_WARNING, "ethyn::Shader: '%s' does not use '%s'", shader.data_->name.c_str(), name.c_str());
    }

    void ShaderAccess::setValue(const Shader& shader, const std::string& name, const void* value, int type, int count)
    {
        const int location = shader.data_->location(name);
        if (location >= 0) SetShaderValueV(shader.data_->shader, location, value, type, count);
    }

    void ShaderAccess::setTexture(ShaderInputs& inputs, const std::string& name, unsigned int textureId)
    {
        const int slot = inputs.nextTextureSlot_++;
        setValue(inputs.shader_, name, &slot, SHADER_UNIFORM_INT);

        rlActiveTextureSlot(slot);
        rlEnableTexture(textureId);
        rlActiveTextureSlot(0);
    }

    Shader ShaderAccess::builtIn(std::weak_ptr<const Shader::Data>& cache, const char* fragmentCode, const std::string& name)
    {
        Shader shader;
        shader.data_ = cache.lock();
        if (!shader.data_)
        {
            shader = compile(shaders::defaultVertex, fragmentCode, name);
            cache = shader.data_;
        }
        return shader;
    }

    Shader Shader::flat()
    {
        static std::weak_ptr<const Data> cache;
        return ShaderAccess::builtIn(cache, shaders::flatFragment, "flat");
    }

    Shader Shader::lit()
    {
        static std::weak_ptr<const Data> cache;
        return ShaderAccess::builtIn(cache, shaders::litFragment, "lit");
    }

    Shader Shader::load(const std::string& path)
    {
        static ResourceCache<Data> shaders;

        Shader shader;
        shader.data_ = shaders.get(path, [&]
        {
            return ShaderAccess::compile(shaders::defaultVertex, readCode(path), path).data_;
        });
        return shader;
    }

    Shader Shader::withVertex(const std::string& path) const
    {
        static std::unordered_map<std::string, ResourceCache<Data>> shadersByFragment;

        Shader shader;
        shader.data_ = shadersByFragment[data_->fragmentCode].get(path, [&]
        {
            return ShaderAccess::compile(readCode(path), data_->fragmentCode, data_->name + " + " + path).data_;
        });
        return shader;
    }
}
