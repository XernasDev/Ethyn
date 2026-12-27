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

    Character& World::addCharacter(const CharacterSettings& settings, Vector3 position)
    {
        auto character = std::unique_ptr<Character>(new Character(settings, position));
        Character& ref = *character;
        add(std::move(character));
        characters_.push_back(&ref);
        return ref;
    }

    Body& World::add(std::unique_ptr<Body> body)
    {
        bodies_.push_back(std::move(body));
        return *bodies_.back();
    }

    void World::remove(const Body& body)
    {
        const auto found = std::find_if(bodies_.begin(), bodies_.end(), [&body](const std::unique_ptr<Body>& p)
        {
            return p.get() == &body;
        });
        if (found == bodies_.end()) return;

        std::erase(characters_, &body);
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
        const Probe point{ origin };

        std::optional<RayHit> nearest;
        for (const auto& body : bodies_)
        {
            if (body->trigger_ || !body->enabled) continue;

            const Collider collider = makeCollider(body->shape_, body->shapeTransform());
            if (measureGap(point, collider).distance <= 0.0f) continue;

            const auto hit = castProbe(point, displacement, collider);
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
        for (Character* character : characters_)
        {
            if (!character->enabled)
            {
                character->previousPosition_ = character->position_;
                continue;
            }

            const Vector3 start = character->position_;
            const float speed = length(character->walkVelocity_) + length(character->momentum_) + gravity_ * dt;
            const float reach = speed * dt + 2.0f * character->settings_.stepHeight + character->settings_.height;

            character->step(dt, gravity_, obstaclesNear(*character, reach));
            collectContacts(*character, start);
        }
    }

    std::vector<Body*> World::obstaclesNear(const Character& character, float reach) const
    {
        const Vector3 center = character.shapeTransform().position;
        std::vector<Body*> obstacles;
        for (const auto& body : bodies_)
        {
            if (body->trigger_ || !body->enabled || areTogether(*body, character)) continue;

            const Collider collider = makeCollider(body->shape_, body->shapeTransform());
            if (length(collider.center - center) <= collider.boundingRadius() + reach)
                obstacles.push_back(body.get());
        }
        return obstacles;
    }

    void World::collectContacts(Character& character, Vector3 start)
    {
        const auto addContact = [&](Body* other)
        {
            const Contact contact{ &character, other }, mirrored{ other, &character };
            if (std::find(currentContacts_.begin(), currentContacts_.end(), contact) == currentContacts_.end()
                && std::find(currentContacts_.begin(), currentContacts_.end(), mirrored) == currentContacts_.end())
                currentContacts_.push_back(contact);
        };

        const Probe before = character.probeAt(start);
        const Probe after  = character.probeAt(character.position_);

        for (Body* body : character.touched_)
            addContact(body);
        for (Body* body : character.obstacles_)
            if (measureGap(after, makeCollider(body->shape_, body->shapeTransform())).distance <= touchDistance)
                addContact(body);

        for (const auto& body : bodies_)
        {
            if (!body->trigger_ || !body->enabled || areTogether(*body, character)) continue;

            const Collider collider = makeCollider(body->shape_, body->shapeTransform());
            const bool inside = measureGap(after, collider).distance <= 0.0f;
            if (inside || castProbe(before, character.position_ - start, collider))
                addContact(body.get());
        }
    }

    void World::notifyContacts()
    {
        const auto missingFrom = [](const std::vector<Contact>& others, const Contact& contact)
        {
            return std::none_of(others.begin(), others.end(), [&contact](const Contact& other)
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
            return std::any_of(removedBodies_.begin(), removedBodies_.end(), [body](const std::unique_ptr<Body>& p)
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
