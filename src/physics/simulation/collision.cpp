#include "physics/simulation/collision.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

#include "math/math3d.h"
#include "physics/simulation/constants.h"

namespace ethyn::physics
{
    namespace
    {
        using Axes = std::array<float, 3>;

        constexpr Axes toAxes(Vector3 v) { return { v.x, v.y, v.z }; }
        constexpr Vector3 toVector(const Axes& axes) { return { axes[0], axes[1], axes[2] }; }

        Vector3 faceNormal(std::size_t axis, float side)
        {
            Axes normal{};
            normal[axis] = side;
            return toVector(normal);
        }

        Vector3 closestInBox(Vector3 point, Vector3 halfExtents)
        {
            return { std::clamp(point.x, -halfExtents.x, halfExtents.x),
                     std::clamp(point.y, -halfExtents.y, halfExtents.y),
                     std::clamp(point.z, -halfExtents.z, halfExtents.z) };
        }

        // The distance to a box is convex along the segment and its slope is linear between
        // the box planes, so the closest point is where that slope crosses zero.
        Vector3 closestOnSegment(Vector3 start, Vector3 segment, Vector3 halfExtents)
        {
            const auto slopeAt = [&](float t)
            {
                const Vector3 point = start + segment * t;
                return dot(point - closestInBox(point, halfExtents), segment);
            };

            const Axes origin = toAxes(start), direction = toAxes(segment), extents = toAxes(halfExtents);
            std::array<float, 8> bounds{ 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
            for (std::size_t axis = 0; axis < 3; ++axis)
            {
                if (direction[axis] == 0.0f) continue;
                bounds[2 + axis * 2] = std::clamp((-extents[axis] - origin[axis]) / direction[axis], 0.0f, 1.0f);
                bounds[3 + axis * 2] = std::clamp(( extents[axis] - origin[axis]) / direction[axis], 0.0f, 1.0f);
            }
            std::sort(bounds.begin(), bounds.end());

            float previousSlope = slopeAt(0.0f);
            if (previousSlope >= 0.0f) return start;

            for (std::size_t i = 1; i < bounds.size(); ++i)
            {
                const float slope = slopeAt(bounds[i]);
                if (slope >= 0.0f)
                {
                    const float ratio = previousSlope / (previousSlope - slope);
                    return start + segment * (bounds[i - 1] + (bounds[i] - bounds[i - 1]) * ratio);
                }
                previousSlope = slope;
            }
            return start + segment;
        }

        Vector3 surfaceNormalAt(Vector3 closest, Vector3 outside, const Collider& collider)
        {
            const Axes offset = toAxes(outside - closest);
            Vector3 mostUpward{ 0.0f, -std::numeric_limits<float>::max(), 0.0f };
            for (std::size_t axis = 0; axis < 3; ++axis)
            {
                if (offset[axis] == 0.0f) continue;
                const Vector3 normal = rotate(faceNormal(axis, offset[axis] > 0.0f ? 1.0f : -1.0f), collider.rotation);
                if (normal.y > mostUpward.y) mostUpward = normal;
            }
            return mostUpward;
        }

        Gap measureOverlap(Vector3 start, Vector3 end, float margins, const Collider& collider)
        {
            const Axes first = toAxes(start), last = toAxes(end), extents = toAxes(collider.halfExtents);
            float depth = std::numeric_limits<float>::max();
            Vector3 normal;
            for (std::size_t axis = 0; axis < 3; ++axis)
            {
                for (const float side : { 1.0f, -1.0f })
                {
                    const float sideDepth = extents[axis] - std::min(first[axis] * side, last[axis] * side);
                    if (sideDepth >= depth) continue;
                    depth = sideDepth;
                    normal = faceNormal(axis, side);
                }
            }

            const Vector3 worldNormal = rotate(normal, collider.rotation);
            const Vector3 point = collider.center + rotate(start, collider.rotation) + worldNormal * depth;
            return { -depth - margins, worldNormal, worldNormal, point };
        }
    }

    float Collider::boundingRadius() const
    {
        return length(halfExtents) + margin;
    }

    Collider makeCollider(const Shape& shape, const Transform& transform)
    {
        const Vector3 scale{ std::fabs(transform.scale.x), std::fabs(transform.scale.y), std::fabs(transform.scale.z) };
        Collider collider{ transform.position, transform.rotation, {}, 0.0f };
        if (const auto* box = std::get_if<Box>(&shape))
            collider.halfExtents = Vector3{ box->size.x * scale.x, box->size.y * scale.y, box->size.z * scale.z } * 0.5f;
        else if (const auto* sphere = std::get_if<Sphere>(&shape))
            collider.margin = sphere->radius * std::max({ scale.x, scale.y, scale.z });
        else if (const auto* capsule = std::get_if<Capsule>(&shape))
        {
            collider.margin = capsule->radius * std::max(scale.x, scale.z);
            collider.halfExtents.y = std::max(capsule->height * scale.y * 0.5f - collider.margin, 0.0f);
        }
        return collider;
    }

    Gap measureGap(const Probe& probe, const Collider& collider)
    {
        const Quaternion toLocal = conjugate(collider.rotation);
        const Vector3 start   = rotate(probe.bottom - collider.center, toLocal);
        const Vector3 segment = rotate({ 0.0f, probe.length, 0.0f }, toLocal);

        const Vector3 inner   = closestOnSegment(start, segment, collider.halfExtents);
        const Vector3 closest = closestInBox(inner, collider.halfExtents);
        const float margins   = probe.radius + collider.margin;
        const float distance  = length(inner - closest);

        if (distance == 0.0f)
            return measureOverlap(start, start + segment, margins, collider);

        const Vector3 normal = rotate((inner - closest) * (1.0f / distance), collider.rotation);
        const Vector3 surfaceNormal = collider.margin > 0.0f ? normal : surfaceNormalAt(closest, inner, collider);
        const Vector3 point = collider.center + rotate(closest, collider.rotation) + normal * collider.margin;
        return { distance - margins, normal, surfaceNormal, point };
    }

    // Shapes are convex: the probe cannot touch one before crossing the plane that separates
    // them, so it can safely move up to that plane, then measure again.
    std::optional<ProbeHit> castProbe(Probe probe, Vector3 displacement, const Collider& collider)
    {
        const Vector3 start = probe.bottom;
        const float minClosing = length(displacement) * slidingTolerance;

        float fraction = 0.0f;
        Gap gap = measureGap(probe, collider);
        for (int i = 0; i < maxCastIterations; ++i)
        {
            const float closing = -dot(displacement, gap.normal);
            const bool touching = gap.distance <= contactTolerance;
            if (closing <= (touching ? minClosing : 0.0f)) return std::nullopt;
            if (touching) break;

            fraction += gap.distance / closing;
            if (fraction >= 1.0f) return std::nullopt;

            probe.bottom = start + displacement * fraction;
            gap = measureGap(probe, collider);
        }
        return ProbeHit{ fraction, gap };
    }
}
