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

    // What moves through the world: an upright capsule, or a point when both sizes are zero.
    struct Probe
    {
        Vector3 bottom;           // Lower end of the inner segment
        float   length = 0.0f;
        float   radius = 0.0f;
    };

    struct Gap
    {
        float   distance;         // Negative when overlapping
        Vector3 normal;           // From the collider to the probe
        Vector3 surfaceNormal;    // On an edge, the most upward of the faces that meet there
        Vector3 point;            // On the surface of the collider
    };

    struct ProbeHit
    {
        float fraction;
        Gap   gap;
    };

    Collider makeCollider(const Shape& shape, const Transform& transform);
    Gap measureGap(const Probe& probe, const Collider& collider);
    std::optional<ProbeHit> castProbe(Probe probe, Vector3 displacement, const Collider& collider);
}
