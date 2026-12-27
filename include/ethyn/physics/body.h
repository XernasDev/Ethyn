#pragma once

#include <ethyn/ecs/module.h>
#include <ethyn/physics/shape.h>

namespace ethyn
{
    namespace physics { class Body; }

    // Solid scenery, centered on its actor and following its transform.
    class Body : public Module
    {
    public:
        explicit Body(const Shape& shape) : shape_(shape) {}

        void onStart() override;
        void onStop() override;

    private:
        Shape          shape_;
        physics::Body* body_ = nullptr;   // Non-owning: Physics owns it
    };
}
