#pragma once

#include <ethyn/ecs/module.h>
#include <ethyn/math/vector3.h>

namespace ethyn
{
    namespace physics { class Character; }

    struct CharacterSettings
    {
        float height     = 1.8f;
        float radius     = 0.3f;
        float maxSlope   = 45.0f;   // Degrees
        float stepHeight = 0.3f;
        float jumpHeight = 1.2f;
    };

    // Moves its actor, whose position is at the feet. The actor cannot have a parent.
    class Character : public Module
    {
    public:
        explicit Character(const CharacterSettings& settings = {});

        void onStart() override;
        void onStop() override;

        void walk(Vector3 velocity);     // Horizontal, kept until the next call
        void jump();                     // Ignored in the air
        void launch(Vector3 velocity);   // Leaves the ground, for jump pads and knockbacks

        bool isGrounded() const;
        Vector3 velocity() const;
        Vector3 smoothPosition() const;  // Where the actor is drawn, between two fixed steps

    private:
        physics::Character& body() const;

        CharacterSettings   settings_;
        physics::Character* body_ = nullptr;   // Non-owning: Physics owns it
    };
}
