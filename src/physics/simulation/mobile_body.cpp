#include "physics/simulation/mobile_body.h"

#include <algorithm>
#include <cmath>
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

        // Keeps only the turn around the vertical axis.
        constexpr Quaternion upright(Quaternion rotation) { return { 0.0f, rotation.y, 0.0f, rotation.w }; }

        // Removes from a motion whatever pushes into the given planes, following the crease
        // between two of them when needed.
        Vector3 constrain(Vector3 motion, const std::vector<Vector3>& normals)
        {
            const auto isFree = [&normals](Vector3 candidate)
            {
                const float tolerance = length(candidate) * slidingTolerance;
                return std::ranges::all_of(normals, [&](Vector3 normal)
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

    MobileBody::MobileBody(const Shape& shape, const BodySettings& settings, Vector3 position, Quaternion rotation)
        : Body(shape, position, upright(rotation), false),
          settings_(settings),
          minGroundNormalY_(std::cos(radians(settings.maxSlope)))
    {
    }

    void MobileBody::setTransform(const Transform& transform)
    {
        const bool teleported = length(transform.position - position_) > 0.0f;
        if (teleported) support_ = nullptr;

        Body::setTransform({ transform.position, upright(transform.rotation), transform.scale });
    }

    void MobileBody::walk(Vector3 velocity)
    {
        walkVelocity_ = horizontal(velocity);
    }

    void MobileBody::jump(float height)
    {
        if (grounded_) jumpHeight_ = height;
    }

    void MobileBody::push(Vector3 impulse)
    {
        accelerate(impulse * (1.0f / settings_.mass));
    }

    void MobileBody::setVelocity(Vector3 velocity)
    {
        walkVelocity_ = {};
        momentum_     = {};
        jumpHeight_   = 0.0f;
        velocity_     = velocity;
        accelerate(velocity);
    }

    void MobileBody::accelerate(Vector3 change)
    {
        momentum_ = momentum_ + change;
        if (grounded_ && momentum_.y > 0.0f) leaveGround();
    }

    float MobileBody::halfHeight() const
    {
        const Collider current = collider();
        return current.halfExtents.y + current.margin;
    }

    // Up to the furthest point that a step can touch, from its center.
    float MobileBody::reach(float dt, float gravity) const
    {
        const float speed = length(walkVelocity_) + length(momentum_) + gravity * dt;
        const float carried = support_ ? length(support_->displacementAt(position_)) : 0.0f;
        const Collider current = collider();
        return current.boundingRadius() + speed * dt + carried + 2.0f * settings_.stepHeight + current.margin + snapMargin;
    }

    void MobileBody::step(float dt, float gravity, std::vector<Body*> obstacles)
    {
        obstacles_ = std::move(obstacles);
        touched_.clear();

        followSupport(dt);
        const Vector3 start = position_;
        pushOutOfObstacles();
        walls_.clear();

        if (jumpHeight_ > 0.0f && grounded_)
        {
            leaveGround();
            momentum_.y += std::sqrt(2.0f * gravity * jumpHeight_);
        }
        jumpHeight_ = 0.0f;

        if (grounded_)
            moveOnGround(dt, gravity);
        else
        {
            slide(walkVelocity_ * dt);
            hitWalls();
            fall(momentum_, dt, gravity);
        }

        velocity_ = (position_ - start) * (1.0f / dt);
    }

    void MobileBody::followSupport(float dt)
    {
        supportVelocity_ = {};
        if (!support_ || !support_->enabled) return;

        const Vector3 displacement = support_->displacementAt(position_);
        if (length(displacement) == 0.0f) return;
        supportVelocity_ = displacement * (1.0f / dt);

        // What it stands on and what stands on it move along: only the others can block it.
        const std::vector<Body*> everything = obstacles_;
        std::erase_if(obstacles_, [this](const Body* body)
        {
            const auto* mobile = dynamic_cast<const MobileBody*>(body);
            return body == support_ || (mobile && mobile->support_ == this);
        });
        slide(displacement);
        obstacles_ = everything;
    }

    void MobileBody::moveOnGround(float dt, float gravity)
    {
        const Vector3 displacement = (walkVelocity_ + horizontal(momentum_)) * dt;
        walkOnGround(displacement);
        hitWalls();

        if (!stickToGround(std::max(settings_.stepHeight, length(displacement))))
        {
            leaveGround();
            fall({}, dt, gravity);   // This step already moved it along its momentum
            return;
        }

        const float speed = length(horizontal(momentum_));
        const float slowed = std::max(speed - settings_.friction * gravity * dt, 0.0f);
        momentum_ = normalized(horizontal(momentum_)) * slowed;
    }

    void MobileBody::pushOutOfObstacles()
    {
        for (int i = 0; i < maxPushIterations; ++i)
        {
            const Vector3 overlap = deepestOverlap();
            if (length(overlap) <= contactTolerance) return;
            position_ = position_ + overlap;
        }
    }

    // The shortest motion that gets out of the obstacle it overlaps the most.
    Vector3 MobileBody::deepestOverlap() const
    {
        const Collider current = collider();
        float depth = 0.0f;
        Vector3 normal;
        for (const Body* body : obstacles_)
        {
            const Gap gap = measureGap(current, body->collider());
            if (-gap.distance <= depth) continue;
            depth = -gap.distance;
            normal = gap.normal;
        }
        return normal * depth;
    }

    void MobileBody::walkOnGround(Vector3 displacement)
    {
        const float distance = length(displacement);
        if (distance == 0.0f) return;

        const float climb = -dot(displacement, groundNormal_) / groundNormal_.y;
        const Vector3 alongGround = normalized(displacement + Vector3{ 0.0f, climb, 0.0f }) * distance;

        const Vector3 start = position_;
        if (!slide(alongGround) || settings_.stepHeight <= 0.0f) return;

        // A wall is in the way: keep going from one step higher if that leads further.
        const Vector3 blocked = position_;
        const std::vector<Hit> blockingWalls = std::exchange(walls_, {});
        position_ = start;
        advance({ 0.0f, settings_.stepHeight, 0.0f });
        slide(displacement);

        const bool climbed = stickToGround(position_.y - start.y)
                          && position_.y - start.y <= settings_.stepHeight + snapMargin
                          && length(horizontal(position_ - start)) > length(horizontal(blocked - start)) + contactTolerance;
        if (climbed) return;

        position_ = blocked;
        walls_ = blockingWalls;
    }

    // Returns whether a wall was hit.
    bool MobileBody::slide(Vector3 displacement)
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
                walls_.push_back(*hit);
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

    void MobileBody::fall(Vector3 velocity, float dt, float gravity)
    {
        const bool falling = momentum_.y - gravity * dt < 0.0f;
        Vector3 displacement = velocity * dt - Vector3{ 0.0f, 0.5f * gravity * dt * dt, 0.0f };
        momentum_.y -= gravity * dt;

        std::vector<Vector3> normals;
        for (int i = 0; i < maxSlideIterations && length(displacement) > 0.0f; ++i)
        {
            const std::optional<Hit> hit = advance(displacement);
            if (!hit) return;

            const bool landed = isWalkable(hit->normal) && isWalkable(hit->surfaceNormal) && displacement.y < 0.0f;
            if (landed)
            {
                if (isEdge(hit->normal, hit->surfaceNormal))
                    position_.y = std::max(position_.y, hit->point.y + halfHeight());

                const Vector3 groundVelocity = hit->body->displacementAt(position_) * (1.0f / dt);
                momentum_ = horizontal(momentum_ - groundVelocity);
                standOn(hit->body, hit->surfaceNormal);
                return;
            }

            if (auto* other = dynamic_cast<MobileBody*>(hit->body)) pushAway(*other, -hit->normal);
            normals.push_back(hit->normal);
            displacement = constrain(displacement * (1.0f - hit->fraction), normals);
            momentum_    = constrain(momentum_, normals);
        }

        // Wedged between steep surfaces: nothing is walkable, but it must still be able to jump.
        if (falling && !normals.empty() && momentum_.y > -contactTolerance)
        {
            momentum_ = {};
            standOn(nullptr, { 0.0f, 1.0f, 0.0f });
        }
    }

    bool MobileBody::stickToGround(float snapDistance)
    {
        // On an edge a round body could sink by up to its radius, but its lowest point stays flat on the surface.
        const float bottom = position_.y - halfHeight();
        const float reach = snapDistance + collider().margin + snapMargin;
        const float lowest = bottom - snapDistance - snapMargin;

        const Hit* ground = nullptr;
        float groundBottom = 0.0f;
        const std::vector<Hit> hits = hitsAlong({ 0.0f, -reach, 0.0f });
        for (const Hit& hit : hits)
        {
            const bool edge = isEdge(hit.normal, hit.surfaceNormal);
            const bool under = !edge || isWalkable(hit.normal) || hit.point.y <= bottom + contactTolerance;
            if (!isWalkable(hit.surfaceNormal) || !under) continue;

            const float resting = bottom - reach * hit.fraction;
            const float candidate = edge ? std::max(resting, hit.point.y) : resting;
            if (candidate < lowest || (ground && candidate <= groundBottom)) continue;
            ground = &hit;
            groundBottom = candidate;
        }
        if (!ground) return false;

        const float previousY = position_.y;
        position_.y += groundBottom - bottom;
        if (length(deepestOverlap()) > snapMargin)
        {
            position_.y = previousY;
            return false;
        }
        standOn(ground->body, ground->surfaceNormal);
        touched_.push_back(ground->body);
        return true;
    }

    void MobileBody::standOn(Body* support, Vector3 normal)
    {
        support_      = support;
        groundNormal_ = normal;
        grounded_     = true;
    }

    void MobileBody::leaveGround()
    {
        momentum_        = momentum_ + supportVelocity_;
        supportVelocity_ = {};
        support_         = nullptr;
        grounded_        = false;
    }

    void MobileBody::hitWalls()
    {
        std::vector<Vector3> normals;
        for (const Hit& wall : walls_)
        {
            const Vector3 normal = normalized(horizontal(wall.normal));
            if (auto* other = dynamic_cast<MobileBody*>(wall.body))
                pushAway(*other, -normal);
            else
                normals.push_back(normal);
        }
        momentum_ = constrain(momentum_, normals);
    }

    void MobileBody::pushAway(MobileBody& other, Vector3 direction)
    {
        const float share       = settings_.mass / (settings_.mass + other.settings_.mass);
        const float speed       = dot(momentum_ + supportVelocity_, direction);
        const float otherSpeed  = dot(other.momentum_ + other.supportVelocity_, direction);
        const float sharedSpeed = otherSpeed + std::max(speed - otherSpeed, 0.0f) * share;
        accelerate(direction * std::min(sharedSpeed - speed, 0.0f));

        // Walking never runs out of speed, but it cannot bring a heavy body to its own.
        const float walkingSpeed = dot(walkVelocity_, direction) * share;
        const float pushedSpeed  = std::max(sharedSpeed, walkingSpeed);
        other.accelerate(direction * (pushedSpeed - otherSpeed));
    }

    std::vector<MobileBody::Hit> MobileBody::hitsAlong(Vector3 displacement) const
    {
        const Collider current = collider();
        std::vector<Hit> hits;
        for (Body* body : obstacles_)
            if (const auto hit = cast(current, displacement, body->collider()))
                hits.push_back({ body, hit->fraction, hit->gap.normal, hit->gap.surfaceNormal, hit->gap.point });
        return hits;
    }

    std::optional<MobileBody::Hit> MobileBody::advance(Vector3 displacement)
    {
        const std::vector<Hit> hits = hitsAlong(displacement);
        const auto first = std::ranges::min_element(hits, {}, &Hit::fraction);
        if (first == hits.end())
        {
            position_ = position_ + displacement;
            return std::nullopt;
        }

        position_ = position_ + displacement * first->fraction;
        touched_.push_back(first->body);
        return *first;
    }

    bool MobileBody::isWall(const Hit& hit) const
    {
        if (!isWalkable(hit.normal) || !isWalkable(hit.surfaceNormal)) return true;

        const float ledgeHeight = hit.point.y - (position_.y - halfHeight());
        return isEdge(hit.normal, hit.surfaceNormal) && ledgeHeight > settings_.stepHeight + snapMargin;
    }
}
