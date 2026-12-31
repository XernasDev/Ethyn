#include "rendering/render_data.h"

#include <utility>

#include "core/raylib_conversions.h"
#include "core/running_flag.h"
#include "rendering/scene_renderer.h"

namespace ethyn
{
    namespace
    {
        bool anySceneRunning = false;   // Of any render, because a scene can use the actors of another one

        // Drawn over a transparent background, colors end up multiplied by their opacity.
        ::Color premultiplied(Color color)
        {
            const auto multiply = [&color](unsigned char channel)
            {
                return static_cast<unsigned char>(channel * color.a / 255);
            };
            return { multiply(color.r), multiply(color.g), multiply(color.b), color.a };
        }
    }

    Render::Data::Data(int width, int height)
        : handle(std::shared_ptr<Data>(std::shared_ptr<void>(), this)),
          output(width, height, TextureFilter::Pixelated)
    {
        setAntialiasing(true);
    }

    Render::Data::~Data()
    {
        sceneRunning_ = true;   // Ignores the scene changes asked while stopping
        if (scene) scene->stop();
    }

    void Render::Data::resize(int width, int height)
    {
        output.resize(width, height);
        if (multisampled_) multisampled_.emplace(width, height);
        overTransparency_.reset();
        beforeMaterial_.reset();

        if (scene) runScene([&] { scene->onResize(width, height); });
    }

    void Render::Data::setAntialiasing(bool enabled)
    {
        if (enabled == antialiasing()) return;

        if (enabled) multisampled_.emplace(width(), height());
        else         multisampled_.reset();

        output.setFilter(filter());
        beforeMaterial_.reset();
    }

    // Smooth edges stay smooth once stretched or displayed in a scene, and hard ones stay hard.
    TextureFilter Render::Data::filter() const
    {
        return antialiasing() ? TextureFilter::Smooth : TextureFilter::Pixelated;
    }

    template <class Call>
    void Render::Data::runScene(const Call& call)
    {
        const RunningFlag running(sceneRunning_);
        const RunningFlag anyRunning(anySceneRunning);
        call();
    }

    void Render::Data::changeScene(std::unique_ptr<Scene> newScene)
    {
        nextScene = std::move(newScene);

        const bool replacesNothing = !scene && !sceneRunning_;
        if (replacesNothing || !anySceneRunning) applySceneChange();
    }

    void Render::Data::applySceneChange()
    {
        while (nextScene)
        {
            std::unique_ptr<Scene> newScene = std::move(*nextScene);
            nextScene.reset();

            runScene([&]
            {
                if (scene) scene->stop();
                scene = std::move(newScene);
                if (scene) scene->attach(handle);
            });
        }
    }

    void Render::Data::fixedUpdate(float step)
    {
        if (scene && !paused) runScene([&] { scene->runFixedUpdate(step); });
    }

    void Render::Data::update(float dt)
    {
        if (scene) runScene([&] { scene->runUpdate(dt); });
    }

    void Render::Data::keepWhile(bool needed, std::optional<TextureFramebuffer>& framebuffer) const
    {
        if (needed && !framebuffer) framebuffer.emplace(width(), height(), filter());
        if (!needed) framebuffer.reset();
    }

    void Render::Data::draw()
    {
        keepWhile(clearColor.a < 255, overTransparency_);
        keepWhile(material != nullptr, beforeMaterial_);

        const TextureFramebuffer& image = beforeMaterial_ ? *beforeMaterial_ : output;
        drawCameras(overTransparency_ ? *overTransparency_ : image);

        if (overTransparency_) imagePass_.draw(overTransparency_->texture(), straightAlpha_, image);
        if (beforeMaterial_) imagePass_.draw(beforeMaterial_->texture(), *material, output);
    }

    void Render::Data::drawCameras(const TextureFramebuffer& destination) const
    {
        BeginTextureMode(multisampled_ ? multisampled_->target() : destination.target());
        ClearBackground(premultiplied(clearColor));
        if (scene) drawScene(*scene);
        EndTextureMode();

        if (multisampled_) multisampled_->resolveInto(destination.target());
    }
}
