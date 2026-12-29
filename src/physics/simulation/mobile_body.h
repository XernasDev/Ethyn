#pragma once

#include <optional>
#include <vector>

#include <ethyn/physics/body.h>

#include "physics/simulation/body.h"
#include "physics/simulation/collision.h"

namespace ethyn::physics
{
    // Falls, walks, pushes and gets pushed. It only turns around the vertical axis.
    class MobileBody : public Body
    {
    public:
        void setTransform(const Transform& transform) override;

        void walk(Vector3 velocity);          // Horizontal, kept until the next call
        void jump(float height);              // Ignored in the air
        void push(Vector3 impulse);
        void setVelocity(Vector3 velocity);

        bool isGrounded() const { return grounded_; }
        Vector3 velocity() const { return velocity_; }
        Vector3 previousPosition() const { return previousPosition_; }

    private:
        friend class World;

        struct Hit
        {
            Body*   body;
            float   fraction;
            Vector3 normal;
            Vector3 surfaceNormal;   // On an edge, the most upward of the faces that meet there
            Vector3 point;
        };

        MobileBody(const Shape& shape, const BodySettings& settings, Vector3 position, Quaternion rotation);

        float halfHeight() const;
        float reach(float dt, float gravity) const;   // The furthest it can go in a step

        void step(float dt, float gravity, std::vector<Body*> obstacles);
        void followSupport(float dt);
        void pushOutOfObstacles();
        Vector3 deepestOverlap() const;
        void moveOnGround(float dt, float gravity);
        void walkOnGround(Vector3 displacement);
        bool slide(Vector3 displacement);
        void fall(Vector3 velocity, float dt, float gravity);

        bool stickToGround(float snapDistance);
        void standOn(Body* support, Vector3 normal);
        void leaveGround();                                    // Keeps the speed of what it stood on
        void hitWalls();
        void pushAway(MobileBody& other, Vector3 direction);   // Shares the speed between both, according to their masses
        void accelerate(Vector3 change);

        std::vector<Hit> hitsAlong(Vector3 displacement) const;
        std::optional<Hit> advance(Vector3 displacement);      // Moves up to the first obstacle

        bool isWalkable(Vector3 normal) const { return normal.y >= minGroundNormalY_; }
        bool isWall(const Hit& hit) const;

        BodySettings settings_;
        float   minGroundNormalY_;
        Vector3 walkVelocity_;
        Vector3 momentum_;               // Every other motion: gravity, jumps, pushes
        Vector3 velocity_;               // What it really did during the last step
        Vector3 supportVelocity_;
        Vector3 groundNormal_ { 0.0f, 1.0f, 0.0f };
        Body*   support_    = nullptr;   // What it stands on, null when wedged between slopes
        float   jumpHeight_ = 0.0f;      // Asked for the next step
        bool    grounded_   = false;
        std::vector<Body*> obstacles_;   // Only valid during a step
        std::vector<Body*> touched_;
        std::vector<Hit> walls_;
    };
}
