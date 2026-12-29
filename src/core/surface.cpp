#include <ethyn/core/surface.h>

#include <algorithm>

#include "core/raylib_conversions.h"
#include "core/running_flag.h"

namespace ethyn
{
    void Surface::remove(const SurfaceObject& object)
    {
        const auto found = std::ranges::find(objects_, &object, &std::unique_ptr<SurfaceObject>::get);
        if (found == objects_.end()) return;

        removedObjects_.push_back(std::move(*found));
        if (!running_) destroyRemoved();
    }

    void Surface::clear()
    {
        for (auto& object : objects_)
            if (object) removedObjects_.push_back(std::move(object));
        if (!running_) destroyRemoved();
    }

    // The objects can use the surface while they are destroyed, hence the local list.
    void Surface::destroyRemoved()
    {
        std::erase(objects_, nullptr);
        const auto removed = std::exchange(removedObjects_, {});
    }

    // Objects can be added or removed while this loop runs, hence the index and the empty places.
    template <class Call>
    void Surface::forEachObject(const Call& call)
    {
        {
            const RunningFlag running(running_);
            for (std::size_t i = 0; i < objects_.size(); ++i)
                if (objects_[i]) call(*objects_[i]);
        }
        destroyRemoved();
    }

    void Surface::fixedUpdate(const float step)
    {
        forEachObject([step](SurfaceObject& object) { object.fixedUpdate(step); });
    }

    void Surface::update(const float dt)
    {
        forEachObject([dt](SurfaceObject& object) { object.update(dt); });
    }

    void Surface::render()
    {
        forEachObject([](SurfaceObject& object) { if (object.visible) object.render(); });
    }

    void Surface::draw()
    {
        ClearBackground(toRaylib(background_));
        forEachObject([](const SurfaceObject& object) { if (object.visible) object.draw(); });
    }

    void Surface::resize(const int width, const int height)
    {
        forEachObject([width, height](const SurfaceObject& object)
        {
            if (object.onResize) object.onResize(width, height);
        });
    }
}
