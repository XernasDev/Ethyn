#pragma once

#include "physics/checks.h"

inline void testRotation()
{
    const Vector3 yawed = ethyn::rotate({ 0.0f, 0.0f, 1.0f }, Quaternion::fromEuler(0.0f, 90.0f, 0.0f));
    checkNear(yawed.x, 1.0f, 1e-5f, "a 90 degree yaw turns Z towards X");

    // Roll, then pitch, then yaw
    const Vector3 all = ethyn::rotate({ 1.0f, 0.0f, 0.0f }, Quaternion::fromEuler(90.0f, 90.0f, 90.0f));
    checkNear(ethyn::length(all - Vector3{ 1.0f, 0.0f, 0.0f }), 0.0f, 1e-5f, "euler angles apply roll, pitch, then yaw");
}
