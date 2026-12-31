#pragma once

#include <raylib.h>

#include <ethyn/math/transform.h>
#include <ethyn/rendering/camera.h>

namespace ethyn
{
    Matrix toMatrix(const Transform& transform);
    Matrix viewMatrix(const Camera& camera);
    Matrix projectionMatrix(const Camera& camera);
    Matrix towardsTexture(const Matrix& projection);   // OpenGL stores what it draws upside down, compared to an image file
}
