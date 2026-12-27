#include <ethyn/physics/character.h>

#include <stdexcept>

#include <ethyn/ecs/actor.h>
#include <ethyn/ecs/scene.h>
#include <ethyn/physics/physics.h>

#include "physics/simulation/character.h"

namespace ethyn
{
    Character::Character(const CharacterSettings& settings)
        : settings_(settings)
    {
    }

    void Character::onStart()
    {
        if (actor().parent())
            throw std::logic_error("ethyn::Character: its actor cannot have a parent");

        body_ = &scene().physics().addCharacter(*this, actor(), settings_);
    }

    void Character::onStop()
    {
        if (body_) scene().physics().remove(*body_);
        body_ = nullptr;
    }

    void Character::walk(Vector3 velocity) { body().walk(velocity); }
    void Character::jump() { body().jump(); }
    void Character::launch(Vector3 velocity) { body().launch(velocity); }

    bool Character::isGrounded() const { return body().isGrounded(); }
    Vector3 Character::velocity() const { return body().velocity(); }

    Vector3 Character::smoothPosition() const
    {
        const Vector3 position = actor().transform.position;
        return body_ ? scene().physics().smoothPosition(*body_, position) : position;
    }

    physics::Character& Character::body() const
    {
        if (!body_)
            throw std::logic_error("ethyn::Character: use it once its actor has started");
        return *body_;
    }
}
