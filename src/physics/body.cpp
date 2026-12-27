#include <ethyn/physics/body.h>

#include <ethyn/ecs/scene.h>
#include <ethyn/physics/physics.h>

namespace ethyn
{
    void Body::onStart()
    {
        body_ = &scene().physics().addBody(*this, actor(), shape_);
    }

    void Body::onStop()
    {
        if (body_) scene().physics().remove(*body_);
        body_ = nullptr;
    }
}
