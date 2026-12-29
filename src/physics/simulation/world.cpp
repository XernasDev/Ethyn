#include "physics/simulation/world.h"

#include <algorithm>
#include <utility>

#include "math/math3d.h"
#include "physics/simulation/collision.h"
#include "physics/simulation/constants.h"

namespace ethyn::physics
{
    namespace
    {
        bool areTogether(const Body& a, const Body& b)
        {
            return &a == &b || (a.owner && a.owner == b.owner);
        }
    }

    Body& World::addStatic(const Shape& shape, Vector3 position, Quaternion rotation)
    {
        return add(std::unique_ptr<Body>(new Body(shape, position, rotation, false)));
    }

    Body& World::addTrigger(const Shape& shape, Vector3 position, Quaternion rotation)
    {
        return add(std::unique_ptr<Body>(new Body(shape, position, rotation, true)));
    }

    MobileBody& World::addMobile(const Shape& shape, const BodySettings& settings, Vector3 position, Quaternion rotation)
    {
        auto mobile = std::unique_ptr<MobileBody>(new MobileBody(shape, settings, position, rotation));
        MobileBody& ref = *mobile;
        add(std::move(mobile));
        mobiles_.push_back(&ref);
        return ref;
    }

    Body& World::add(std::unique_ptr<Body> body)
    {
        bodies_.push_back(std::move(body));
        return *bodies_.back();
    }

    void World::remove(const Body& body)
    {
        const auto found = std::ranges::find_if(bodies_, [&body](const std::unique_ptr<Body>& p)
        {
            return p.get() == &body;
        });
        if (found == bodies_.end()) return;

        std::erase(mobiles_, &body);
        for (MobileBody* mobile : mobiles_)
            if (mobile->support_ == &body) mobile->support_ = nullptr;

        const auto involvesBody = [&body](const Contact& contact)
        {
            return contact.first == &body || contact.second == &body;
        };
        std::erase_if(contacts_, involvesBody);
        std::erase_if(currentContacts_, involvesBody);

        if (notifying_) removedBodies_.push_back(std::move(*found));
        bodies_.erase(found);
    }

    std::optional<RayHit> World::raycast(Vector3 origin, Vector3 direction, float maxDistance) const
    {
        const Vector3 displacement = normalized(direction) * maxDistance;
        Collider point;
        point.center = origin;

        std::optional<RayHit> nearest;
        for (const auto& body : bodies_)
        {
            if (body->trigger_ || !body->enabled) continue;

            const Collider collider = body->collider();
            if (measureGap(point, collider).distance <= 0.0f) continue;

            const auto hit = cast(point, displacement, collider);
            if (!hit) continue;

            const float distance = hit->fraction * maxDistance;
            if (!nearest || distance < nearest->distance)
                nearest = RayHit{ body.get(), hit->gap.point, hit->gap.surfaceNormal, distance };
        }
        return nearest;
    }

    void World::step(float dt)
    {
        move(dt);
        notifyContacts();
    }

    void World::move(float dt)
    {
        if (dt <= 0.0f) return;

        currentContacts_.clear();

        // From bottom to top, so that a body moves after the one that carries it.
        std::ranges::stable_sort(mobiles_, {}, [](const MobileBody* mobile) { return mobile->position_.y; });
        for (MobileBody* mobile : mobiles_)
            mobile->previousPosition_ = mobile->position_;

        for (MobileBody* mobile : mobiles_)
        {
            if (!mobile->enabled) continue;

            mobile->step(dt, gravity_, obstaclesNear(*mobile, mobile->reach(dt, gravity_)));
            collectContacts(*mobile);
        }

        for (const auto& body : bodies_)
        {
            const bool mobile = std::ranges::contains(mobiles_, body.get());
            if (!mobile) body->previousPosition_ = body->position_;
            body->previousRotation_ = body->rotation_;
        }
    }

    std::vector<Body*> World::obstaclesNear(const MobileBody& mobile, float reach) const
    {
        std::vector<Body*> obstacles;
        for (const auto& body : bodies_)
        {
            if (body->trigger_ || !body->enabled || areTogether(*body, mobile)) continue;

            if (length(body->position_ - mobile.position_) <= body->collider().boundingRadius() + reach)
                obstacles.push_back(body.get());
        }
        return obstacles;
    }

    void World::collectContacts(MobileBody& mobile)
    {
        const auto addContact = [&](Body* other)
        {
            const Contact contact{ &mobile, other }, mirrored{ other, &mobile };
            if (!std::ranges::contains(currentContacts_, contact) && !std::ranges::contains(currentContacts_, mirrored))
                currentContacts_.push_back(contact);
        };

        const Collider after = mobile.collider();
        Collider before = after;
        before.center = mobile.previousPosition_;

        for (Body* body : mobile.touched_)
            addContact(body);
        for (Body* body : mobile.obstacles_)
            if (measureGap(after, body->collider()).distance <= touchDistance)
                addContact(body);

        for (const auto& body : bodies_)
        {
            if (!body->trigger_ || !body->enabled || areTogether(*body, mobile)) continue;

            const Collider zone = body->collider();
            const bool inside = measureGap(after, zone).distance <= 0.0f;
            if (inside || cast(before, mobile.position_ - mobile.previousPosition_, zone))
                addContact(body.get());
        }
    }

    void World::notifyContacts()
    {
        const auto missingFrom = [](const std::vector<Contact>& others, const Contact& contact)
        {
            return std::ranges::none_of(others, [&contact](const Contact& other)
            {
                return other == contact || other == Contact{ contact.second, contact.first };
            });
        };

        std::vector<Contact> started, ended;
        for (const Contact& contact : currentContacts_)
            if (missingFrom(contacts_, contact)) started.push_back(contact);
        for (const Contact& contact : contacts_)
            if (missingFrom(currentContacts_, contact)) ended.push_back(contact);
        contacts_ = currentContacts_;

        const auto isRemoved = [this](const Body* body)
        {
            return std::ranges::any_of(removedBodies_, [body](const std::unique_ptr<Body>& p)
            {
                return p.get() == body;
            });
        };
        const auto notify = [&isRemoved](const std::vector<Contact>& changes, std::function<void(Body&)> Body::* callback)
        {
            for (const Contact& contact : changes)
            {
                for (const auto& [body, other] : { contact, Contact{ contact.second, contact.first } })
                    if (!isRemoved(body) && !isRemoved(other) && body->*callback) (body->*callback)(*other);
            }
        };

        notifying_ = true;
        notify(ended, &Body::onSeparate);
        notify(started, &Body::onContact);
        notifying_ = false;
        removedBodies_.clear();
    }
}
