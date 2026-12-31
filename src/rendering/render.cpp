#include <ethyn/rendering/render.h>

#include <raylib.h>

#include "core/require_window.h"
#include "rendering/material/texture_access.h"
#include "rendering/render_access.h"
#include "rendering/render_data.h"

namespace ethyn
{
    Render::Render(int width, int height)
    {
        requireWindow("Render");

        data_ = std::make_shared<Data>(width, height);
        RenderAccess::add(data_);
    }

    Render::Render(std::shared_ptr<Data> data)
        : data_(std::move(data))
    {
    }

    // The handle given to a scene does not keep its render alive, a copy does.
    Render::Render(const Render& other)
        : data_(other.data_->shared_from_this())
    {
    }

    Render& Render::operator=(const Render& other)
    {
        data_ = other.data_->shared_from_this();
        return *this;
    }

    void Render::changeScene(std::unique_ptr<Scene> scene) { data_->changeScene(std::move(scene)); }
    void Render::clearScene() { changeScene(nullptr); }
    Scene* Render::scene() const { return data_->scene.get(); }

    Texture Render::texture() const
    {
        return TextureAccess::keepingAlive(data_->shared_from_this(), data_->output.texture());
    }

    void Render::changeMaterial(std::unique_ptr<Material> material) { data_->material = std::move(material); }
    void Render::clearMaterial() { changeMaterial(nullptr); }
    Material* Render::currentMaterial() const { return data_->material.get(); }

    int Render::width() const { return data_->width(); }
    int Render::height() const { return data_->height(); }

    void Render::setResolution(int width, int height)
    {
        data_->followsWindow = false;
        data_->resize(width, height);
    }

    void Render::setClearColor(Color color) { data_->clearColor = color; }
    Color Render::clearColor() const { return data_->clearColor; }

    void Render::setAntialiasing(bool enabled) { data_->setAntialiasing(enabled); }
    bool Render::antialiasing() const { return data_->antialiasing(); }

    void Render::setPaused(bool paused) { data_->paused = paused; }
    bool Render::isPaused() const { return data_->paused; }

    Vector2 Render::toLocal(Vector2 windowPoint) const
    {
        return { windowPoint.x * static_cast<float>(width())  / static_cast<float>(GetScreenWidth()),
                 windowPoint.y * static_cast<float>(height()) / static_cast<float>(GetScreenHeight()) };
    }
}
