#pragma once

#include <optional>
#include <vector>

#include <ethyn/physics/character.h>

#include "physics/simulation/body.h"
#include "physics/simulation/collision.h"

namespace ethyn::physics
{
    class World;

    // An upright capsule whose position is at its feet. Its rotation never affects collisions.
    class Character : public Body
    {
    public:
        void walk(Vector3 velocity);     // Horizontal, kept until the next call
        void jump();                     // Ignored in the air
        void launch(Vector3 velocity);   // Leaves the ground, for jump pads and knockbacks

        bool isGrounded() const { return grounded_; }
        Vector3 velocity() const { return velocity_; }
        Vector3 previousPosition() const { return previousPosition_; }
        const CharacterSettings& settings() const { return settings_; }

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

        Character(const CharacterSettings& settings, Vector3 position);

        Transform shapeTransform() const override;
        Probe probeAt(Vector3 feet) const;

        void step(float dt, float gravity, std::vector<Body*> obstacles);
        void pushOutOfObstacles();
        Vector3 deepestOverlap() const;
        void walkOnGround(Vector3 displacement);
        bool slide(Vector3 displacement);
        void fall(float dt, float gravity);
        bool stickToGround(float snapDistance);

        std::vector<Hit> hitsAlong(Vector3 displacement) const;
        std::optional<Hit> advance(Vector3 displacement);   // Moves up to the first obstacle

        bool isWalkable(Vector3 normal) const { return normal.y >= minGroundNormalY_; }
        bool isWall(const Hit& hit) const;

        CharacterSettings settings_;
        float   minGroundNormalY_;
        Vector3 walkVelocity_;
        Vector3 momentum_;               // Gravity, jumps and launches, zero on the ground
        Vector3 velocity_;
        Vector3 previousPosition_;
        Vector3 groundNormal_ { 0.0f, 1.0f, 0.0f };
        bool    grounded_ = false;
        bool    jumping_  = false;
        std::vector<Body*> obstacles_;   // Only valid during a step
        std::vector<Body*> touched_;
    };
}
