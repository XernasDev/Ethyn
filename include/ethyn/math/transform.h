#pragma once

#include <ethyn/math/quaternion.h>
#include <ethyn/math/vector3.h>

namespace ethyn
{
    struct Transform
    {
        Vector3    position {};
        Quaternion rotation {};
        Vector3    scale    { 1.0f, 1.0f, 1.0f };

        void lookAt(Vector3 target);
    };
}
