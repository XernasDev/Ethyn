#pragma once

#include <concepts>
#include <memory>
#include <utility>

#include <ethyn/rendering/drawable.h>
#include <ethyn/rendering/material/material.h>
#include <ethyn/rendering/model.h>

namespace ethyn
{
    class RenderingModule : public Drawable
    {
    public:
        // Keeps the colors and textures of the model file.
        explicit RenderingModule(Model model, Shader shader = Shader::lit())
            : model(std::move(model)), shader_(std::move(shader))
        {
        }

        template <std::derived_from<Material> T>
        RenderingModule(Model model, T material)
            : model(std::move(model)), shader_(material.shader), material_(std::make_unique<T>(std::move(material)))
        {
        }

        template <std::derived_from<Material> T>
        void setMaterial(T material) { material_ = std::make_unique<T>(std::move(material)); }

        template <std::derived_from<Material> T>
        T* material() const { return dynamic_cast<T*>(material_.get()); }

        bool isTransparent() const override { return material_ && material_->isTransparent(); }

        void draw(RenderPass& pass) const override;

        Model model;

    private:
        Shader shader_;
        std::unique_ptr<Material> material_;
    };
}
