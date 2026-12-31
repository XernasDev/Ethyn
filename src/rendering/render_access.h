#pragma once

#include <memory>
#include <vector>

#include <ethyn/rendering/render.h>

namespace ethyn
{
    // What the engine does with every living render, whoever holds it.
    struct RenderAccess
    {
        static void add(const std::shared_ptr<Render::Data>& render);

        static void fixedUpdateAll(float step);
        static void updateAll(float dt);
        static void drawAll();
        static void clearAll();   // A scene that displays its own render would keep it alive forever

        static void followWindow(const Render& render);
        static void drawOnWindow(const Render& render);

    private:
        template <class Call>
        static void forEach(const Call& call);

        // From the oldest to the newest. Only observes them: they live as long as the handles sharing them.
        static inline std::vector<std::weak_ptr<Render::Data>> renders_;
    };
}
