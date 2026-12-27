#include <ethyn/physics/physics.h>

#include <stdexcept>

#include <ethyn/ecs/actor.h>
#include <ethyn/ecs/module.h>
#include <ethyn/physics/character.h>

#include "math/math3d.h"
#include "physics/simulation/world.h"

namespace ethyn
{
    Physics::Physics()
        : world_(std::make_unique<physics::World>())
    {
    }

    Physics::~Physics() = default;

    void Physics::setGravity(float gravity)
    {
        if (gravity < 0.0f)
            throw std::invalid_argument("ethyn::Physics: gravity pulls down, it cannot be negative");

        world_->setGravity(gravity);
    }

    float Physics::gravity() const { return world_->gravity(); }

    std::optional<RaycastHit> Physics::raycast(Vector3 origin, Vector3 direction, float maxDistance) const
    {
        return world_->raycast(origin, direction, maxDistance).transform([](const physics::RayHit& hit)
        {
            return RaycastHit{ hit.body->actor, hit.point, hit.normal, hit.distance };
        });
    }

    physics::Body& Physics::addBody(const Module& module, Actor& actor, const Shape& shape)
    {
        physics::Body& body = world_->addStatic(shape, {});
        body.setTransform(actor.worldTransform());
        link(module, actor, body, nullptr);
        return body;
    }

    physics::Body& Physics::addTrigger(const Module& module, Actor& actor, const Shape& shape)
    {
        physics::Body& body = world_->addTrigger(shape, {});
        body.setTransform(actor.worldTransform());
        link(module, actor, body, nullptr);
        return body;
    }

    physics::Character& Physics::addCharacter(const Module& module, Actor& actor, const CharacterSettings& settings)
    {
        physics::Character& character = world_->addCharacter(settings, actor.transform.position);
        link(module, actor, character, &character);
        return character;
    }

    void Physics::link(const Module& module, Actor& actor, physics::Body& body, physics::Character* character)
    {
        body.actor = &actor;
        body.owner = &actor;
        while (body.owner->parent()) body.owner = body.owner->parent();
        body.onContact  = [&actor](physics::Body& other) { actor.notifyContact(*other.actor); };
        body.onSeparate = [&actor](physics::Body& other) { actor.notifySeparation(*other.actor); };
        links_.push_back({ &module, &actor, &body, character });
    }

    void Physics::remove(const physics::Body& body)
    {
        std::erase_if(links_, [&body](const Link& link) { return link.body == &body; });
        world_->remove(body);
    }

    void Physics::step(float dt)
    {
        for (const Link& link : links_)
        {
            link.body->enabled = link.module->active;
            if (link.character)
                link.character->setPosition(link.actor->transform.position);
            else
                link.body->setTransform(link.actor->worldTransform());
        }

        world_->move(dt);

        for (const Link& link : links_)
            if (link.character) link.actor->transform.position = link.character->position();

        world_->notifyContacts();
    }

    // A character moved by hand since the last step is already where it should be drawn.
    Vector3 Physics::smoothPosition(const physics::Character& character, Vector3 actorPosition) const
    {
        const Vector3 position = character.position();
        const bool moved = length(actorPosition - position) > 0.0f;
        if (moved) return actorPosition;

        const Vector3 previous = character.previousPosition();
        return previous + (position - previous) * stepFraction_;
    }
}
