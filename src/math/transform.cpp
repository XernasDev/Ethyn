#include <ethyn/math/transform.h>

#include <cmath>

#include "math/math3d.h"

namespace ethyn
{
    void Transform::lookAt(Vector3 target)
    {
        const Vector3 direction = normalized(target - position);
        if (length(direction) == 0.0f) return;

        const float pitch = std::asin(direction.y);
        const float yaw   = std::atan2(-direction.x, -direction.z);
        rotation = Quaternion::fromEuler(degrees(pitch), degrees(yaw), 0.0f);
    }
}
