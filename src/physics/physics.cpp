#include <ethyn/physics/physics.h>

#include <stdexcept>

#include <ethyn/ecs/actor.h>
#include <ethyn/ecs/module.h>
#include <ethyn/physics/body.h>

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
        const Transform transform = actor.worldTransform();
        physics::Body& body = world_->addStatic(shape, transform.position, transform.rotation);
        link(module, actor, body, nullptr);
        return body;
    }

    physics::Body& Physics::addTrigger(const Module& module, Actor& actor, const Shape& shape)
    {
        const Transform transform = actor.worldTransform();
        physics::Body& body = world_->addTrigger(shape, transform.position, transform.rotation);
        link(module, actor, body, nullptr);
        return body;
    }

    physics::MobileBody& Physics::addMobileBody(const Module& module, Actor& actor, const Shape& shape, const BodySettings& settings)
    {
        const Transform transform = actor.transform;
        physics::MobileBody& body = world_->addMobile(shape, settings, transform.position, transform.rotation);
        link(module, actor, body, &body);
        return body;
    }

    void Physics::link(const Module& module, Actor& actor, physics::Body& body, physics::MobileBody* mobile)
    {
        body.setTransform(actor.worldTransform());
        body.actor = &actor;
        body.owner = &actor;
        while (body.owner->parent()) body.owner = body.owner->parent();
        body.onContact  = [&actor](physics::Body& other) { actor.notifyContact(*other.actor); };
        body.onSeparate = [&actor](physics::Body& other) { actor.notifySeparation(*other.actor); };
        links_.push_back({ &module, &actor, &body, mobile });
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
            link.body->setTransform(link.actor->worldTransform());
        }

        world_->move(dt);

        for (const Link& link : links_)
            if (link.mobile) link.actor->transform.position = link.mobile->position();

        world_->notifyContacts();
    }

    void Physics::teleport(const Actor& actor)
    {
        for (const Link& link : links_)
        {
            const Actor* ancestor = link.actor;
            while (ancestor && ancestor != &actor) ancestor = ancestor->parent();
            if (ancestor) link.body->teleport(link.actor->worldTransform());
        }
    }

    void Physics::showTeleports()
    {
        for (const Link& link : links_)
        {
            if (!link.mobile) continue;

            const Vector3 position = link.actor->transform.position;
            const bool teleported = length(position - link.mobile->position()) > 0.0f;
            link.actor->glideFrom(teleported ? position : link.mobile->previousPosition());
        }
    }
}
