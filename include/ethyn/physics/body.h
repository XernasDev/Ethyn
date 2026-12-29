#pragma once

#include <ethyn/ecs/module.h>
#include <ethyn/math/vector3.h>
#include <ethyn/physics/shape.h>

namespace ethyn
{
    namespace physics
    {
        class Body;
        class MobileBody;
    }

    struct BodySettings
    {
        float mass       = 0.0f;    // Kilograms. Without a mass, only the game moves the body
        float friction   = 1.0f;    // How fast it stops sliding on the ground, 0 on ice
        float stepHeight = 0.0f;    // Highest step climbed without jumping
        float maxSlope   = 45.0f;   // Degrees, slides down when it is steeper
    };

    // Solid, centered on its actor and following its transform. It carries the bodies that stand on it.
    // With a mass it also falls, pushes and gets pushed. It stays upright, and its actor cannot have a parent.
    class Body : public Module
    {
    public:
        explicit Body(const Shape& shape, const BodySettings& settings = {});

        void onStart() override;
        void onStop() override;

        // These need a mass.
        void walk(Vector3 velocity);          // Horizontal, added to the other motions and kept until the next call
        void jump(float height);              // Ignored in the air
        void push(Vector3 impulse);           // The heavier the body, the smaller the effect
        void setVelocity(Vector3 velocity);   // Replaces every motion, for jump pads and knockbacks

        bool isGrounded() const;
        Vector3 velocity() const;             // Relative to the body it stands on

    private:
        physics::MobileBody& mobile() const;

        Shape                shape_;
        BodySettings         settings_;
        physics::Body*       body_   = nullptr;   // Non-owning: Physics owns it
        physics::MobileBody* mobile_ = nullptr;   // The same one, null without a mass
    };
}
