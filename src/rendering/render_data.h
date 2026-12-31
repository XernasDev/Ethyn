#pragma once

#include <memory>
#include <optional>

#include <ethyn/rendering/render.h>

#include "rendering/image_pass.h"
#include "rendering/multisampled_framebuffer.h"
#include "rendering/shader_access.h"
#include "rendering/texture_framebuffer.h"

namespace ethyn
{
    struct Render::Data : std::enable_shared_from_this<Render::Data>
    {
        Data(int width, int height);
        ~Data();

        int width() const { return output.texture().width(); }
        int height() const { return output.texture().height(); }
        void resize(int width, int height);

        void setAntialiasing(bool enabled);
        bool antialiasing() const { return multisampled_.has_value(); }

        void changeScene(std::unique_ptr<Scene> newScene);
        void applySceneChange();

        void fixedUpdate(float step);
        void update(float dt);
        void draw();

        Render handle;   // The one given to the scene. It does not own this render, which would never be freed otherwise

        std::unique_ptr<Scene> scene;
        std::optional<std::unique_ptr<Scene>> nextScene;
        std::unique_ptr<Material> material;
        Color clearColor = colors::rayWhite;
        bool paused = false;
        bool followsWindow = true;   // Only read for the render of the window

        TextureFramebuffer output;

    private:
        TextureFilter filter() const;
        void keepWhile(bool needed, std::optional<TextureFramebuffer>& framebuffer) const;
        void drawCameras(const TextureFramebuffer& destination) const;

        template <class Call>
        void runScene(const Call& call);

        std::optional<MultisampledFramebuffer> multisampled_;     // Empty without antialiasing
        std::optional<TextureFramebuffer> overTransparency_;      // What the cameras draw, empty with an opaque background
        std::optional<TextureFramebuffer> beforeMaterial_;        // Empty without a material
        ShaderMaterial straightAlpha_ { ShaderAccess::straightAlpha() };
        ImagePass imagePass_;
        bool sceneRunning_ = false;
    };
}
