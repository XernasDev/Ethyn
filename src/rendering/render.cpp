#include <ethyn/rendering/render.h>

#include <optional>
#include <stdexcept>

#include "core/raylib_conversions.h"
#include "rendering/multisampled_framebuffer.h"
#include "rendering/scene_renderer.h"

namespace ethyn
{
    struct Render::Target
    {
        RenderTexture2D renderTexture{};
        std::optional<MultisampledFramebuffer> multisampled;   // Empty without antialiasing
    };

    namespace
    {
        // The texture of a Render holds colors already multiplied by their opacity.
        ::Color premultiplied(Color color)
        {
            const auto multiply = [&color](unsigned char channel)
            {
                return static_cast<unsigned char>(channel * color.a / 255);
            };
            return { multiply(color.r), multiply(color.g), multiply(color.b), color.a };
        }
    }

    Render::Render(int width, int height)
        : target_(std::make_unique<Target>())
    {
        if (!IsWindowReady())
            throw std::logic_error("ethyn::Render: create the Window before any Render");

        target_->renderTexture = LoadRenderTexture(width, height);
        if (target_->renderTexture.id == 0)
            throw std::runtime_error("ethyn::Render: failed to create the render texture");

        setAntialiasing(true);
        size = { static_cast<float>(width), static_cast<float>(height) };
    }

    Render::~Render()
    {
        sceneRunning_ = true;   // Ignores the scene changes asked while stopping
        if (scene_) scene_->stop();
        UnloadRenderTexture(target_->renderTexture);
    }

    void Render::changeScene(std::unique_ptr<Scene> scene)
    {
        nextScene_ = std::move(scene);
        if (!sceneRunning_) applySceneChange();
    }

    void Render::clearScene()
    {
        changeScene(nullptr);
    }

    int Render::width() const { return target_->renderTexture.texture.width; }
    int Render::height() const { return target_->renderTexture.texture.height; }

    void Render::setAntialiasing(bool enabled)
    {
        if (enabled == antialiasing()) return;

        if (enabled) target_->multisampled.emplace(width(), height());
        else         target_->multisampled.reset();
    }

    bool Render::antialiasing() const { return target_->multisampled.has_value(); }

    Vector2 Render::toLocal(Vector2 windowPoint) const
    {
        const float sx = size.x > 0.0f ? static_cast<float>(width())  / size.x : 1.0f;
        const float sy = size.y > 0.0f ? static_cast<float>(height()) / size.y : 1.0f;
        return { (windowPoint.x - position.x) * sx,
                 (windowPoint.y - position.y) * sy };
    }

    template <class Call>
    void Render::runScene(const Call& call)
    {
        struct RunningFlag
        {
            explicit RunningFlag(bool& flag) : flag(flag) { flag = true; }
            ~RunningFlag() { flag = false; }

            bool& flag;
        };

        const RunningFlag running(sceneRunning_);
        call();
    }

    void Render::applySceneChange()
    {
        while (nextScene_)
        {
            std::unique_ptr<Scene> scene = std::move(*nextScene_);
            nextScene_.reset();

            runScene([&]
            {
                if (scene_) scene_->stop();
                scene_ = std::move(scene);
                if (scene_) scene_->attach(*this);
            });
        }
    }

    void Render::fixedUpdate(float step)
    {
        if (!scene_ || paused) return;

        runScene([this, step] { scene_->runFixedUpdate(step); });
        applySceneChange();
    }

    void Render::update(float dt)
    {
        if (!scene_ || paused) return;

        runScene([this, dt] { scene_->runUpdate(dt); });
        applySceneChange();
    }

    void Render::render()
    {
        if (!scene_) return;

        const auto& multisampled = target_->multisampled;

        BeginTextureMode(multisampled ? multisampled->target() : target_->renderTexture);
        ClearBackground(premultiplied(clearColor_));
        drawScene(*scene_);
        EndTextureMode();

        if (multisampled) multisampled->resolveInto(target_->renderTexture);
    }

    void Render::draw() const
    {
        const Texture2D& texture = target_->renderTexture.texture;
        const Rectangle source { 0.0f, 0.0f,
                                static_cast<float>(texture.width),
                                -static_cast<float>(texture.height) };
        const Rectangle destination { position.x, position.y, size.x, size.y };

        BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
        DrawTexturePro(texture, source, destination, ::Vector2{ 0.0f, 0.0f }, 0.0f, premultiplied(tint));
        EndBlendMode();
    }

    void Render::resizeTexture(int width, int height)
    {
        if (width <= 0 || height <= 0) return;   // minimized window reports 0x0

        RenderTexture2D fresh = LoadRenderTexture(width, height);
        if (fresh.id == 0)
            throw std::runtime_error("ethyn::Render: failed to resize the render texture");

        UnloadRenderTexture(target_->renderTexture);   // only after the new one succeeded
        target_->renderTexture = fresh;
        if (antialiasing()) target_->multisampled.emplace(width, height);
        size = { static_cast<float>(width), static_cast<float>(height) };

        if (scene_) scene_->onResize(width, height);
    }
}
