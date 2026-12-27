#include <ethyn/rendering/camera.h>

#include <raylib.h>
#include <raymath.h>

#include <ethyn/ecs/scene.h>
#include <ethyn/rendering/render.h>

#include "rendering/matrices.h"

namespace ethyn
{
    Camera::Camera(Projection projection, int layer)
        : projection(projection), layer(layer)
    {
    }

    Vector2 Camera::toScreen(Vector3 worldPoint) const
    {
        const Matrix viewProjection = MatrixMultiply(viewMatrix(*this), projectionMatrix(*this));
        const ::Quaternion clip = QuaternionTransform({ worldPoint.x, worldPoint.y, worldPoint.z, 1.0f }, viewProjection);

        const Render& render = scene().render();
        return { (0.5f + clip.x / clip.w * 0.5f) * static_cast<float>(render.width()),
                 (0.5f - clip.y / clip.w * 0.5f) * static_cast<float>(render.height()) };
    }

    Vector3 Camera::toWorld(Vector2 screenPoint, float distance) const
    {
        const Matrix projection = projectionMatrix(*this);
        const Matrix cameraToWorld = MatrixInvert(viewMatrix(*this));

        const Render& render = scene().render();
        const float x = screenPoint.x / static_cast<float>(render.width())  * 2.0f - 1.0f;
        const float y = 1.0f - screenPoint.y / static_cast<float>(render.height()) * 2.0f;

        const float w = this->projection.type == Projection::Type::Perspective ? distance : 1.0f;
        const ::Vector3 viewPoint { (x * w - projection.m12) / projection.m0,
                                    (y * w - projection.m13) / projection.m5,
                                    -distance };
        const ::Vector3 worldPoint = Vector3Transform(viewPoint, cameraToWorld);
        return { worldPoint.x, worldPoint.y, worldPoint.z };
    }
}
