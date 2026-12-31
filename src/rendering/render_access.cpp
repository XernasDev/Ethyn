#include "rendering/render_access.h"

#include <cstddef>
#include <ranges>

#include <raylib.h>

#include "core/raylib_conversions.h"
#include "rendering/material/texture_access.h"
#include "rendering/render_data.h"

namespace ethyn
{
    void RenderAccess::add(const std::shared_ptr<Render::Data>& render)
    {
        renders_.push_back(render);
    }

    // Renders can be created or freed while this loop runs, hence the index, and a single one kept alive at a time.
    template <class Call>
    void RenderAccess::forEach(const Call& call)
    {
        for (std::size_t i = 0; i < renders_.size(); ++i)
            if (const std::shared_ptr<Render::Data> render = renders_[i].lock()) call(*render);
    }

    void RenderAccess::fixedUpdateAll(float step)
    {
        forEach([step](Render::Data& render) { render.fixedUpdate(step); });
        forEach([](Render::Data& render) { render.applySceneChange(); });
    }

    void RenderAccess::updateAll(float dt)
    {
        std::erase_if(renders_, [](const std::weak_ptr<Render::Data>& render) { return render.expired(); });

        forEach([dt](Render::Data& render) { render.update(dt); });
        forEach([](Render::Data& render) { render.applySceneChange(); });
    }

    // The newest first: a scene creates the renders it displays, so they are ready when it is drawn.
    void RenderAccess::drawAll()
    {
        for (const std::weak_ptr<Render::Data>& observed : renders_ | std::views::reverse)
            if (const std::shared_ptr<Render::Data> render = observed.lock()) render->draw();
    }

    void RenderAccess::clearAll()
    {
        forEach([](Render::Data& render)
        {
            render.changeScene(nullptr);
            render.material.reset();
        });
    }

    void RenderAccess::followWindow(const Render& render)
    {
        Render::Data& data = *render.data_;
        const int width  = GetScreenWidth();
        const int height = GetScreenHeight();

        const bool minimized = width <= 0 || height <= 0;
        const bool sameSize  = width == data.width() && height == data.height();
        if (data.followsWindow && !minimized && !sameSize) data.resize(width, height);
    }

    void RenderAccess::drawOnWindow(const Render& render)
    {
        const Texture2D image = toRaylib(render.data_->output.texture());
        const Rectangle source { 0.0f, 0.0f, static_cast<float>(image.width), static_cast<float>(image.height) };
        const Rectangle destination { 0.0f, 0.0f, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) };

        ClearBackground(toRaylib(colors::black));
        DrawTexturePro(image, source, destination, ::Vector2{ 0.0f, 0.0f }, 0.0f, toRaylib(colors::white));
    }
}
