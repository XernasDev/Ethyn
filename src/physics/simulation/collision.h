#pragma once

#include <optional>

#include <ethyn/math/transform.h>
#include <ethyn/physics/shape.h>

namespace ethyn::physics
{
    // Every shape is a box with a margin around it: a sphere is a point, a capsule is a segment.
    struct Collider
    {
        Vector3    center;
        Quaternion rotation;
        Vector3    halfExtents;
        float      margin = 0.0f;

        float boundingRadius() const;
    };

    struct Gap
    {
        float   distance;         // Negative when overlapping
        Vector3 normal;           // From the obstacle to the mover
        Vector3 surfaceNormal;    // On an edge, the most upward of the faces that meet there
        Vector3 point;            // On the surface of the obstacle
    };

    struct CastHit
    {
        float fraction;
        Gap   gap;
    };

    Collider makeCollider(const Shape& shape, const Transform& transform);
    Gap measureGap(const Collider& mover, const Collider& obstacle);
    std::optional<CastHit> cast(const Collider& mover, Vector3 displacement, const Collider& obstacle);
}
