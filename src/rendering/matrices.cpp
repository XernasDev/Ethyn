#include "rendering/matrices.h"

#include <utility>

#include <raymath.h>

#include <ethyn/ecs/scene.h>
#include <ethyn/rendering/render.h>

#include "rendering/constants.h"

namespace ethyn
{
    Matrix toMatrix(const Transform& transform)
    {
        const auto& [position, rotation, scale] = transform;
        const Matrix scaling     = MatrixScale(scale.x, scale.y, scale.z);
        const Matrix orientation = QuaternionToMatrix({ rotation.x, rotation.y, rotation.z, rotation.w });
        const Matrix translation = MatrixTranslate(position.x, position.y, position.z);

        return MatrixMultiply(MatrixMultiply(scaling, orientation), translation);
    }

    Matrix viewMatrix(const Camera& camera)
    {
        Transform transform = camera.actor().smoothTransform();
        transform.scale = { 1.0f, 1.0f, 1.0f };
        return MatrixInvert(toMatrix(transform));
    }

    Matrix projectionMatrix(const Camera& camera)
    {
        const Render& render = camera.scene().render();
        const double width  = render.width();
        const double height = render.height();
        const double aspect = width / height;

        const Projection& projection = camera.projection;
        const double halfHeight = projection.size * 0.5;

        switch (projection.type)
        {
            case Projection::Type::Perspective:
                return MatrixPerspective(projection.size * DEG2RAD, aspect, nearDistance, farDistance);
            case Projection::Type::Orthographic:
                return MatrixOrtho(-halfHeight * aspect, halfHeight * aspect, -halfHeight, halfHeight, -farDistance, farDistance);
            case Projection::Type::Screen:
                return MatrixOrtho(0.0, width, height, 0.0, -farDistance, farDistance);
        }
        std::unreachable();
    }

    Matrix towardsTexture(const Matrix& projection)
    {
        return MatrixMultiply(projection, MatrixScale(1.0f, -1.0f, 1.0f));
    }
}
