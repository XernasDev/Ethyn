#include "audio/placement.h"

#include <algorithm>

#include <ethyn/audio/sound_source.h>
#include <ethyn/ecs/scene.h>
#include <ethyn/rendering/camera.h>

#include "audio/constants.h"
#include "math/math3d.h"

namespace ethyn
{
    namespace
    {
        const Camera* listener(const Actor& actor)
        {
            for (const Camera* camera : actor.scene().all<Camera>())
                if (camera->active && camera->layer == actor.worldLayer()) return camera;
            return nullptr;
        }

        Placement heardFrom(const Camera& camera, Vector3 position, float range)
        {
            const Projection& projection = camera.projection;
            if (projection.type == Projection::Type::Screen) return {};

            const bool flat = projection.type == Projection::Type::Orthographic;

            const Transform ear = camera.actor().worldTransform();
            Vector3 offset = rotate(position - ear.position, conjugate(ear.rotation));
            if (flat) offset.z = 0.0f;   // The height of a map or 2D camera is not visible, so not audible either

            const float distance = length(offset);
            const float sideways = flat ? projection.size : std::max(distance, closestDistance);

            return { .volume = distance < range ? 1.0f - distance / range : 0.0f,
                     .pan    = std::clamp(offset.x / sideways, -1.0f, 1.0f) };
        }
    }

    Placement placementOf(const SoundSource& source)
    {
        const Actor& actor = source.actor();
        const Camera* camera = listener(actor);
        return camera ? heardFrom(*camera, actor.worldTransform().position, source.range) : Placement{ .volume = 0.0f };
    }
}
