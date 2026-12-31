#pragma once

#include <concepts>
#include <memory>
#include <utility>

#include <ethyn/ecs/scene.h>
#include <ethyn/math/vector2.h>
#include <ethyn/rendering/material/color.h>
#include <ethyn/rendering/material/material.h>
#include <ethyn/rendering/material/texture.h>

namespace ethyn
{
    // Lightweight handle, like Texture. The engine runs its scene and draws it into a texture, to display in another scene.
    // It lives as long as one of its copies or its texture is used.
    class Render
    {
    public:
        Render(int width, int height);

        Render(const Render& other);
        Render& operator=(const Render& other);

        // Called while the engine runs the scenes, replacing one waits for the end of the current update.
        template <std::derived_from<Scene> T, class... Args>
        T& setScene(Args&&... args)
        {
            auto scene = std::make_unique<T>(std::forward<Args>(args)...);
            T& ref = *scene;
            changeScene(std::move(scene));
            return ref;
        }

        void clearScene();
        Scene* scene() const;

        Texture texture() const;   // Always shows the last image, whatever changes in the render

        // Redraws the image of the scene through a shader, which finds it in baseTexture.
        template <std::derived_from<Material> T>
        void setMaterial(T material) { changeMaterial(std::make_unique<T>(std::move(material))); }

        void clearMaterial();

        template <std::derived_from<Material> T>
        T* material() const { return dynamic_cast<T*>(currentMaterial()); }

        int width() const;
        int height() const;
        void setResolution(int width, int height);   // The render of the window stops following its size, and is stretched

        void setClearColor(Color color);
        Color clearColor() const;

        void setAntialiasing(bool enabled);   // On by default, turn it off to keep the hard edges of pixel art
        bool antialiasing() const;

        void setPaused(bool paused);   // Keeps displaying the scene, and only runs the modules with runsWhenPaused
        bool isPaused() const;

        Vector2 toLocal(Vector2 windowPoint) const;   // For the render of the window

    private:
        friend struct RenderAccess;
        struct Data;

        explicit Render(std::shared_ptr<Data> data);

        void changeScene(std::unique_ptr<Scene> scene);
        void changeMaterial(std::unique_ptr<Material> material);
        Material* currentMaterial() const;

        std::shared_ptr<Data> data_;
    };
}
