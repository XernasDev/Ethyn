#include "physics/simulation/collision.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <vector>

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
            std::ranges::sort(bounds);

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

        // A sphere, a capsule or a point, as opposed to a box.
        bool isRound(const Collider& collider)
        {
            return collider.halfExtents.x == 0.0f && collider.halfExtents.z == 0.0f;
        }

        Gap measureRoundGap(const Collider& round, const Collider& obstacle)
        {
            const Quaternion toLocal = conjugate(obstacle.rotation);
            const Vector3 halfSegment = rotate({ 0.0f, round.halfExtents.y, 0.0f }, round.rotation);
            const Vector3 start   = rotate(round.center - halfSegment - obstacle.center, toLocal);
            const Vector3 segment = rotate(halfSegment * 2.0f, toLocal);

            const Vector3 inner   = closestOnSegment(start, segment, obstacle.halfExtents);
            const Vector3 closest = closestInBox(inner, obstacle.halfExtents);
            const float margins   = round.margin + obstacle.margin;
            const float distance  = length(inner - closest);

            if (distance == 0.0f)
                return measureOverlap(start, start + segment, margins, obstacle);

            const Vector3 normal = rotate((inner - closest) * (1.0f / distance), obstacle.rotation);
            const Vector3 surfaceNormal = obstacle.margin > 0.0f ? normal : surfaceNormalAt(closest, inner, obstacle);
            const Vector3 point = obstacle.center + rotate(closest, obstacle.rotation) + normal * obstacle.margin;
            return { distance - margins, normal, surfaceNormal, point };
        }

        using BoxAxes = std::array<Vector3, 3>;

        BoxAxes axesOf(const Collider& box)
        {
            return { rotate({ 1.0f, 0.0f, 0.0f }, box.rotation),
                     rotate({ 0.0f, 1.0f, 0.0f }, box.rotation),
                     rotate({ 0.0f, 0.0f, 1.0f }, box.rotation) };
        }

        float extentAlong(Vector3 direction, const BoxAxes& axes, Vector3 halfExtents)
        {
            return std::fabs(dot(axes[0], direction)) * halfExtents.x
                 + std::fabs(dot(axes[1], direction)) * halfExtents.y
                 + std::fabs(dot(axes[2], direction)) * halfExtents.z;
        }

        // How far apart two boxes are, seen along one direction.
        struct Separation
        {
            Vector3 normal;      // From the obstacle to the mover
            float   offset;      // Between the centers
            float   extents;     // Of both boxes

            float distance() const { return offset - extents; }
        };

        // Two boxes are apart as soon as they are along a face normal, or along the cross product of two edges.
        std::vector<Separation> separationsOf(const Collider& mover, const Collider& obstacle)
        {
            const BoxAxes moverAxes = axesOf(mover), obstacleAxes = axesOf(obstacle);
            std::vector<Separation> separations;
            separations.reserve(15);

            const auto add = [&](Vector3 direction)
            {
                const float offset = dot(mover.center - obstacle.center, direction);
                const float extents = extentAlong(direction, moverAxes, mover.halfExtents)
                                    + extentAlong(direction, obstacleAxes, obstacle.halfExtents);
                separations.push_back({ offset < 0.0f ? -direction : direction, std::fabs(offset), extents });
            };

            for (const Vector3 axis : obstacleAxes) add(axis);
            for (const Vector3 axis : moverAxes) add(axis);
            for (const Vector3 moverEdge : moverAxes)
            {
                for (const Vector3 obstacleEdge : obstacleAxes)
                {
                    const Vector3 direction = cross(moverEdge, obstacleEdge);
                    const bool parallel = length(direction) < parallelTolerance;
                    if (!parallel) add(normalized(direction));
                }
            }
            return separations;
        }

        // The faces come first in the list, so they win over the edges when both are as far.
        const Separation& widest(const std::vector<Separation>& separations)
        {
            const Separation* best = &separations.front();
            for (const Separation& separation : separations)
                if (separation.distance() > best->distance() + contactTolerance) best = &separation;
            return *best;
        }

        Gap toGap(const Separation& separation, const Collider& mover, const Collider& obstacle)
        {
            const Vector3 local = rotate(mover.center - obstacle.center, conjugate(obstacle.rotation));
            const Vector3 point = obstacle.center + rotate(closestInBox(local, obstacle.halfExtents), obstacle.rotation);
            return { separation.distance(), separation.normal, separation.normal, point };
        }

        std::optional<CastHit> castBox(const Collider& mover, Vector3 displacement, const Collider& obstacle)
        {
            const float minClosing = length(displacement) * slidingTolerance;
            const std::vector<Separation> separations = separationsOf(mover, obstacle);

            const Separation* last = nullptr;   // The last direction along which they meet
            float enter = 0.0f, leave = 1.0f;
            for (const Separation& separation : separations)
            {
                const float closing = -dot(displacement, separation.normal);
                const bool apart = separation.distance() > -seamTolerance;
                if (apart && closing <= minClosing) return std::nullopt;

                if (closing > 0.0f)
                    leave = std::min(leave, (separation.offset + separation.extents) / closing);
                else if (closing < 0.0f)
                    leave = std::min(leave, separation.distance() / closing);

                if (!apart) continue;
                const float meeting = std::max(separation.distance(), 0.0f) / closing;
                if (last && meeting <= enter) continue;
                enter = meeting;
                last  = &separation;
            }

            const bool overlapping = !last;
            if (overlapping)
            {
                last = &widest(separations);
                if (-dot(displacement, last->normal) <= minClosing) return std::nullopt;
            }
            else if (enter >= leave) return std::nullopt;

            Collider met = mover;
            met.center = mover.center + displacement * enter;
            return CastHit{ enter, toGap(*last, met, obstacle) };
        }

        // Shapes are convex: the mover cannot touch one before crossing the plane that separates
        // them, so it can safely move up to that plane, then measure again.
        std::optional<CastHit> castRound(Collider mover, Vector3 displacement, const Collider& obstacle)
        {
            const Vector3 start = mover.center;
            const float minClosing = length(displacement) * slidingTolerance;

            float fraction = 0.0f;
            Gap gap = measureGap(mover, obstacle);
            for (int i = 0; i < maxCastIterations; ++i)
            {
                const float closing = -dot(displacement, gap.normal);
                const bool touching = gap.distance <= contactTolerance;
                if (closing <= (touching ? minClosing : 0.0f)) return std::nullopt;
                if (touching) break;

                fraction += gap.distance / closing;
                if (fraction >= 1.0f) return std::nullopt;

                mover.center = start + displacement * fraction;
                gap = measureGap(mover, obstacle);
            }
            return CastHit{ fraction, gap };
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

    Gap measureGap(const Collider& mover, const Collider& obstacle)
    {
        if (isRound(mover)) return measureRoundGap(mover, obstacle);
        if (!isRound(obstacle)) return toGap(widest(separationsOf(mover, obstacle)), mover, obstacle);

        const Gap reversed = measureRoundGap(obstacle, mover);
        const Vector3 point = reversed.point + reversed.normal * reversed.distance;
        return { reversed.distance, -reversed.normal, -reversed.normal, point };
    }

    std::optional<CastHit> cast(const Collider& mover, Vector3 displacement, const Collider& obstacle)
    {
        const bool betweenBoxes = !isRound(mover) && !isRound(obstacle);
        return betweenBoxes ? castBox(mover, displacement, obstacle) : castRound(mover, displacement, obstacle);
    }
}
