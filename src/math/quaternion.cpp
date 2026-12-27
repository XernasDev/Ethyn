#include <ethyn/math/quaternion.h>

#include <cmath>

#include "math/math3d.h"

namespace ethyn
{
    Quaternion Quaternion::fromEuler(float pitch, float yaw, float roll)
    {
        const float sx = std::sin(radians(pitch) * 0.5f), cx = std::cos(radians(pitch) * 0.5f);
        const float sy = std::sin(radians(yaw)   * 0.5f), cy = std::cos(radians(yaw)   * 0.5f);
        const float sz = std::sin(radians(roll)  * 0.5f), cz = std::cos(radians(roll)  * 0.5f);

        return { cy * sx * cz + sy * cx * sz,
                 sy * cx * cz - cy * sx * sz,
                 cy * cx * sz - sy * sx * cz,
                 cy * cx * cz + sy * sx * sz };
    }
}
