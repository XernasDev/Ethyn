#include "rendering/scene_renderer.h"

#include <algorithm>
#include <format>
#include <stdexcept>
#include <vector>

#include <ethyn/ecs/scene.h>
#include <ethyn/rendering/camera.h>
#include <ethyn/rendering/drawable.h>
#include <ethyn/rendering/light_source.h>

#include "rendering/render_pass.h"

namespace ethyn
{
    namespace
    {
        std::vector<Camera*> activeCameras(const Scene& scene)
        {
            std::vector<Camera*> cameras = scene.all<Camera>();
            std::erase_if(cameras, [](const Camera* camera) { return !camera->active; });
            std::ranges::stable_sort(cameras, {}, &Camera::layer);

            const auto twin = std::ranges::adjacent_find(cameras, {}, &Camera::layer);
            if (twin != cameras.end())
                throw std::logic_error(std::format("ethyn::Camera: '{}' and '{}' are both active on layer {}",
                                                   twin[0]->actor().name(), twin[1]->actor().name(), twin[0]->layer));
            return cameras;
        }

        void drawLayer(const std::vector<Drawable*>& drawables, const Camera& camera, RenderPass& pass)
        {
            struct Entry
            {
                const Drawable* drawable;
                float depth;
            };

            // Flat layers are ordered by depth only, so that position.z decides what covers what.
            const bool flat = camera.projection.type != Projection::Type::Perspective;

            std::vector<Entry> sorted;
            for (const Drawable* drawable : drawables)
            {
                if (!drawable->active || drawable->actor().worldLayer() != camera.layer) continue;

                if (flat || drawable->isTransparent())
                    sorted.push_back({ drawable, pass.depth(drawable->actor()) });
                else
                    drawable->draw(pass);
            }

            std::ranges::stable_sort(sorted, {}, &Entry::depth);
            for (const Entry& entry : sorted)
                entry.drawable->draw(pass);
        }
    }

    void drawScene(const Scene& scene)
    {
        const std::vector<Drawable*> drawables = scene.all<Drawable>();
        const std::vector<LightSource*> lights = scene.all<LightSource>();
        const std::vector<Camera*> cameras = activeCameras(scene);

        if (cameras.empty() && !drawables.empty())
            throw std::logic_error("ethyn::Scene: add an active Camera to display its actors");

        for (const Camera* camera : cameras)
        {
            RenderPass pass(scene, *camera, lights);
            drawLayer(drawables, *camera, pass);
        }
    }
}
