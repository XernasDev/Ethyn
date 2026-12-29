#pragma once

#include <ethyn/ecs/module.h>
#include <ethyn/physics/shape.h>

namespace ethyn
{
    namespace physics { class Body; }

    // Detects the bodies that have a mass, without blocking them.
    class Trigger : public Module
    {
    public:
        explicit Trigger(const Shape& shape) : shape_(shape) {}

        void onStart() override;
        void onStop() override;

    private:
        Shape          shape_;
        physics::Body* body_ = nullptr;   // Non-owning: Physics owns it
    };
}
