#include <ethyn/physics/trigger.h>

#include <ethyn/ecs/scene.h>
#include <ethyn/physics/physics.h>

namespace ethyn
{
    void Trigger::onStart()
    {
        body_ = &scene().physics().addTrigger(*this, actor(), shape_);
    }

    void Trigger::onStop()
    {
        if (body_) scene().physics().remove(*body_);
        body_ = nullptr;
    }
}
