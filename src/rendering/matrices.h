#pragma once

#include <raylib.h>

#include <ethyn/ecs/actor.h>
#include <ethyn/math/transform.h>
#include <ethyn/rendering/camera.h>

namespace ethyn
{
    // Where an actor is drawn, as opposed to where the game logic sees it.
    Transform renderTransform(const Actor& actor);

    Matrix toMatrix(const Transform& transform);
    Matrix viewMatrix(const Camera& camera);
    Matrix projectionMatrix(const Camera& camera);
}
