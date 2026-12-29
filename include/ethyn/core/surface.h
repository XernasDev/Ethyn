#pragma once

#include <concepts>
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

#include <ethyn/core/surface_object.h>
#include <ethyn/rendering/material/color.h>

namespace ethyn
{
    class Surface
    {
    public:
        Surface() = default;

        Surface(const Surface&) = delete;
        Surface& operator=(const Surface&) = delete;

        template <std::derived_from<SurfaceObject> T, class... Args>
        T& add(Args&&... args)
        {
            auto object = std::make_unique<T>(std::forward<Args>(args)...);
            T& ref = *object;
            objects_.push_back(std::move(object));
            return ref;
        }

        // Called from a running object, the destruction waits for the end of the current update.
        void remove(const SurfaceObject& object);
        void clear();
        std::size_t count() const { return objects_.size() - removedObjects_.size(); }

        void setBackground(Color color) { background_ = color; }
        Color background() const { return background_; }

        void fixedUpdate(float step);
        void update(float dt);   // Logic
        void render();           // Render passes
        void draw();             // Clear and final draw

        void resize(int width, int height);

    private:
        template <class Call>
        void forEachObject(const Call& call);

        void destroyRemoved();

        std::vector<std::unique_ptr<SurfaceObject>> objects_;          // A removed one leaves an empty place until the loop is over
        std::vector<std::unique_ptr<SurfaceObject>> removedObjects_;   // Kept alive until the loop is over
        bool running_ = false;
        Color background_ = colors::rayWhite;
    };
}
