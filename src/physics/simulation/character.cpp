#include "physics/simulation/character.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

#include "math/math3d.h"
#include "physics/simulation/constants.h"

namespace ethyn::physics
{
    namespace
    {
        bool isEdge(Vector3 normal, Vector3 surfaceNormal)
        {
            return dot(normal, surfaceNormal) < 0.9999f;
        }

        // Removes from a motion whatever pushes into the given planes, following the crease
        // between two of them when needed.
        Vector3 constrain(Vector3 motion, const std::vector<Vector3>& normals)
        {
            const auto isFree = [&normals](Vector3 candidate)
            {
                const float tolerance = length(candidate) * slidingTolerance;
                return std::all_of(normals.begin(), normals.end(), [&](Vector3 normal)
                {
                    return dot(candidate, normal) >= -tolerance;
                });
            };

            if (isFree(motion)) return motion;

            for (const Vector3 normal : normals)
            {
                if (dot(motion, normal) >= 0.0f) continue;
                const Vector3 alongPlane = motion - normal * dot(motion, normal);
                if (isFree(alongPlane)) return alongPlane;
            }
            for (std::size_t i = 0; i < normals.size(); ++i)
            {
                for (std::size_t j = i + 1; j < normals.size(); ++j)
                {
                    const Vector3 crease = normalized(cross(normals[i], normals[j]));
                    const Vector3 alongCrease = crease * dot(motion, crease);
                    if (isFree(alongCrease)) return alongCrease;
                }
            }
            return {};
        }
    }

    Character::Character(const CharacterSettings& settings, Vector3 position)
        : Body(Capsule{ settings.height, settings.radius }, position, {}, false),
          settings_(settings),
          minGroundNormalY_(std::cos(radians(settings.maxSlope))),
          previousPosition_(position)
    {
        if (settings.radius <= 0.0f || settings.height < 2.0f * settings.radius)
            throw std::invalid_argument("ethyn::physics::Character: the height must be at least twice the radius");
    }

    void Character::walk(Vector3 velocity)
    {
        walkVelocity_ = horizontal(velocity);
    }

    void Character::jump()
    {
        if (grounded_) jumping_ = true;
    }

    void Character::launch(Vector3 velocity)
    {
        momentum_ = velocity;
        grounded_ = false;
        jumping_  = false;
    }

    Transform Character::shapeTransform() const
    {
        return { position_ + Vector3{ 0.0f, settings_.height * 0.5f, 0.0f } };
    }

    Probe Character::probeAt(Vector3 feet) const
    {
        return { feet + Vector3{ 0.0f, settings_.radius, 0.0f },
                 settings_.height - 2.0f * settings_.radius,
                 settings_.radius };
    }

    void Character::step(float dt, float gravity, std::vector<Body*> obstacles)
    {
        previousPosition_ = position_;
        obstacles_ = std::move(obstacles);
        touched_.clear();
        pushOutOfObstacles();

        if (jumping_)
        {
            momentum_ = { 0.0f, std::sqrt(2.0f * gravity * settings_.jumpHeight), 0.0f };
            grounded_ = false;
            jumping_  = false;
        }

        const Vector3 walked = walkVelocity_ * dt;
        if (grounded_)
        {
            walkOnGround(walked);
            grounded_ = stickToGround(std::max(settings_.stepHeight, length(walked)));
        }
        else
            slide(walked);

        if (!grounded_) fall(dt, gravity);

        velocity_ = (position_ - previousPosition_) * (1.0f / dt);
    }

    void Character::pushOutOfObstacles()
    {
        for (int i = 0; i < maxPushIterations; ++i)
        {
            const Vector3 overlap = deepestOverlap();
            if (length(overlap) <= contactTolerance) return;
            position_ = position_ + overlap;
        }
    }

    // The shortest motion that gets out of the obstacle it overlaps the most.
    Vector3 Character::deepestOverlap() const
    {
        float depth = 0.0f;
        Vector3 normal;
        for (const Body* body : obstacles_)
        {
            const Gap gap = measureGap(probeAt(position_), makeCollider(body->shape_, body->shapeTransform()));
            if (-gap.distance <= depth) continue;
            depth = -gap.distance;
            normal = gap.normal;
        }
        return normal * depth;
    }

    void Character::walkOnGround(Vector3 displacement)
    {
        const float distance = length(displacement);
        if (distance == 0.0f) return;

        const float climb = -dot(displacement, groundNormal_) / groundNormal_.y;
        const Vector3 alongGround = normalized(displacement + Vector3{ 0.0f, climb, 0.0f }) * distance;

        const Vector3 start = position_;
        if (!slide(alongGround) || settings_.stepHeight <= 0.0f) return;

        // A wall is in the way: keep going from one step higher if that leads further.
        const Vector3 blocked = position_;
        position_ = start;
        advance({ 0.0f, settings_.stepHeight, 0.0f });
        slide(displacement);

        const bool climbed = stickToGround(position_.y - start.y)
                          && position_.y - start.y <= settings_.stepHeight + snapMargin
                          && length(horizontal(position_ - start)) > length(horizontal(blocked - start)) + contactTolerance;
        if (!climbed) position_ = blocked;
    }

    // Returns whether a wall was hit.
    bool Character::slide(Vector3 displacement)
    {
        bool hitWall = false;
        std::vector<Vector3> normals;
        for (int i = 0; i < maxSlideIterations && length(displacement) > 0.0f; ++i)
        {
            const std::optional<Hit> hit = advance(displacement);
            if (!hit) break;

            displacement = displacement * (1.0f - hit->fraction);
            if (isWall(*hit))
            {
                hitWall = true;
                normals.push_back(normalized(horizontal(hit->normal)));
                displacement = constrain(displacement, normals);
            }
            if (dot(displacement, hit->normal) < 0.0f)
            {
                normals.push_back(hit->normal);
                displacement = constrain(displacement, normals);
            }
        }
        return hitWall;
    }

    void Character::fall(float dt, float gravity)
    {
        const bool falling = momentum_.y - gravity * dt < 0.0f;
        Vector3 displacement = momentum_ * dt - Vector3{ 0.0f, 0.5f * gravity * dt * dt, 0.0f };
        momentum_.y -= gravity * dt;

        std::vector<Vector3> normals;
        for (int i = 0; i < maxSlideIterations && length(displacement) > 0.0f; ++i)
        {
            const std::optional<Hit> hit = advance(displacement);
            if (!hit) return;

            const bool landed = isWalkable(hit->normal) && isWalkable(hit->surfaceNormal) && displacement.y < 0.0f;
            if (landed)
            {
                position_.y = std::max(position_.y, isEdge(hit->normal, hit->surfaceNormal) ? hit->point.y : position_.y);
                groundNormal_ = hit->surfaceNormal;
                momentum_ = {};
                grounded_ = true;
                return;
            }

            normals.push_back(hit->normal);
            displacement = constrain(displacement * (1.0f - hit->fraction), normals);
            momentum_    = constrain(momentum_, normals);
        }

        // Wedged between steep surfaces: nothing is walkable, but it must still be able to jump.
        if (falling && !normals.empty() && momentum_.y > -contactTolerance)
        {
            groundNormal_ = { 0.0f, 1.0f, 0.0f };
            momentum_ = {};
            grounded_ = true;
        }
    }

    bool Character::stickToGround(float snapDistance)
    {
        // On an edge the capsule could sink by up to its radius, but the feet stay flat on the surface.
        const float reach = snapDistance + settings_.radius + snapMargin;
        const float lowestFeet = position_.y - snapDistance - snapMargin;

        const Hit* ground = nullptr;
        float groundFeet = 0.0f;
        const std::vector<Hit> hits = hitsAlong({ 0.0f, -reach, 0.0f });
        for (const Hit& hit : hits)
        {
            const bool edge = isEdge(hit.normal, hit.surfaceNormal);
            const bool underFeet = !edge || isWalkable(hit.normal) || hit.point.y <= position_.y + contactTolerance;
            if (!isWalkable(hit.surfaceNormal) || !underFeet) continue;

            const float restingFeet = position_.y - reach * hit.fraction;
            const float feet = edge ? std::max(restingFeet, hit.point.y) : restingFeet;
            if (feet < lowestFeet || (ground && feet <= groundFeet)) continue;
            ground = &hit;
            groundFeet = feet;
        }
        if (!ground) return false;

        const float previousFeet = position_.y;
        position_.y = groundFeet;
        if (length(deepestOverlap()) > snapMargin)
        {
            position_.y = previousFeet;
            return false;
        }
        groundNormal_ = ground->surfaceNormal;
        touched_.push_back(ground->body);
        return true;
    }

    std::vector<Character::Hit> Character::hitsAlong(Vector3 displacement) const
    {
        std::vector<Hit> hits;
        for (Body* body : obstacles_)
        {
            const Collider collider = makeCollider(body->shape_, body->shapeTransform());
            if (const auto hit = castProbe(probeAt(position_), displacement, collider))
                hits.push_back({ body, hit->fraction, hit->gap.normal, hit->gap.surfaceNormal, hit->gap.point });
        }
        return hits;
    }

    std::optional<Character::Hit> Character::advance(Vector3 displacement)
    {
        const std::vector<Hit> hits = hitsAlong(displacement);
        const auto first = std::min_element(hits.begin(), hits.end(), [](const Hit& a, const Hit& b)
        {
            return a.fraction < b.fraction;
        });
        if (first == hits.end())
        {
            position_ = position_ + displacement;
            return std::nullopt;
        }

        position_ = position_ + displacement * first->fraction;
        touched_.push_back(first->body);
        return *first;
    }

    bool Character::isWall(const Hit& hit) const
    {
        if (!isWalkable(hit.normal) || !isWalkable(hit.surfaceNormal)) return true;

        const float ledgeHeight = hit.point.y - position_.y;
        return isEdge(hit.normal, hit.surfaceNormal) && ledgeHeight > settings_.stepHeight + snapMargin;
    }
}
