#pragma once

#include <concepts>
#include <memory>
#include <optional>
#include <utility>

#include <ethyn/core/surface_object.h>
#include <ethyn/ecs/scene.h>
#include <ethyn/math/vector2.h>
#include <ethyn/rendering/material/color.h>

namespace ethyn
{
    class Render : public SurfaceObject
    {
    public:
        Render(int width, int height);
        ~Render() override;

        // Called from the running scene, the change waits for the end of the current update.
        template <std::derived_from<Scene> T, class... Args>
        T& setScene(Args&&... args)
        {
            auto scene = std::make_unique<T>(std::forward<Args>(args)...);
            T& ref = *scene;
            changeScene(std::move(scene));
            return ref;
        }

        void clearScene();
        Scene* scene() const { return scene_.get(); }

        int width() const;
        int height() const;

        void setClearColor(Color color) { clearColor_ = color; }
        Color clearColor() const { return clearColor_; }

        void setAntialiasing(bool enabled);   // On by default, turn it off to keep the hard edges of pixel art
        bool antialiasing() const;

        Vector2 toLocal(Vector2 windowPoint) const;
        void resizeTexture(int width, int height);

        void fixedUpdate(float step) override;
        void update(float dt) override;
        void render() override;
        void draw() const override;

        bool paused = false;   // Keeps displaying the scene, and only runs the modules with runsWhenPaused

    private:
        struct Target;

        void changeScene(std::unique_ptr<Scene> scene);
        void applySceneChange();

        template <class Call>
        void runScene(const Call& call);

        std::unique_ptr<Target> target_;
        std::unique_ptr<Scene> scene_;
        std::optional<std::unique_ptr<Scene>> nextScene_;
        bool sceneRunning_ = false;
        Color clearColor_ = colors::blank;
    };
}
