#include <ethyn/core/surface.h>

#include "core/raylib_conversions.h"

namespace ethyn
{
    void Surface::remove(const SurfaceObject& object)
    {
        std::erase_if(objects_, [&object](const std::unique_ptr<SurfaceObject>& p)
        {
            return p.get() == &object;
        });
    }

    void Surface::clear()
    {
        objects_.clear();
    }

    void Surface::fixedUpdate(const float step) const
    {
        for (std::size_t i = 0; i < objects_.size(); ++i)
            objects_[i]->fixedUpdate(step);
    }

    void Surface::update(const float dt) const
    {
        for (std::size_t i = 0; i < objects_.size(); ++i)
            objects_[i]->update(dt);
    }

    void Surface::render() const
    {
        for (std::size_t i = 0; i < objects_.size(); ++i)
            if (objects_[i]->visible)
                objects_[i]->render();
    }

    void Surface::draw() const
    {
        ClearBackground(toRaylib(background_));
        for (const auto& object : objects_)
            if (object->visible)
                object->draw();
    }

    void Surface::resize(const int width, const int height) const
    {
        for (const auto& object : objects_)
            if (object->onResize) object->onResize(width, height);
    }
}
