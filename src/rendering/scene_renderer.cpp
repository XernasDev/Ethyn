#include "rendering/scene_renderer.h"

#include <algorithm>
#include <stdexcept>
#include <string>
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
            std::stable_sort(cameras.begin(), cameras.end(), [](const Camera* a, const Camera* b)
            {
                return a->layer < b->layer;
            });

            for (std::size_t i = 1; i < cameras.size(); ++i)
                if (cameras[i - 1]->layer == cameras[i]->layer)
                    throw std::logic_error("ethyn::Camera: '" + cameras[i - 1]->actor().name() + "' and '"
                                           + cameras[i]->actor().name() + "' are both active on layer "
                                           + std::to_string(cameras[i]->layer));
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

            std::stable_sort(sorted.begin(), sorted.end(), [](const Entry& a, const Entry& b)
            {
                return a.depth < b.depth;
            });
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
