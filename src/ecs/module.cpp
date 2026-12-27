#include <ethyn/ecs/module.h>

#include <ethyn/ecs/actor.h>

namespace ethyn
{
    Scene& Module::scene() const { return actor_->scene(); }
}
