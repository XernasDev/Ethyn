#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "physics/simulation/body.h"
#include "physics/simulation/mobile_body.h"

namespace ethyn::physics
{
    struct RayHit
    {
        Body*   body = nullptr;
        Vector3 point;
        Vector3 normal;
        float   distance = 0.0f;
    };

    class World
    {
    public:
        World() = default;

        World(const World&) = delete;
        World& operator=(const World&) = delete;

        Body& addStatic(const Shape& shape, Vector3 position, Quaternion rotation = {});
        Body& addTrigger(const Shape& shape, Vector3 position, Quaternion rotation = {});
        MobileBody& addMobile(const Shape& shape, const BodySettings& settings, Vector3 position, Quaternion rotation = {});

        void remove(const Body& body);

        void setGravity(float gravity) { gravity_ = gravity; }
        float gravity() const { return gravity_; }

        // Ignores triggers and any body that contains the origin.
        std::optional<RayHit> raycast(Vector3 origin, Vector3 direction, float maxDistance) const;

        void step(float dt);        // Both of the following
        void move(float dt);
        void notifyContacts();

    private:
        struct Contact
        {
            Body* first;
            Body* second;
            bool operator==(const Contact&) const = default;
        };

        Body& add(std::unique_ptr<Body> body);
        std::vector<Body*> obstaclesNear(const MobileBody& mobile, float reach) const;
        void collectContacts(MobileBody& mobile);

        std::vector<std::unique_ptr<Body>> bodies_;
        std::vector<std::unique_ptr<Body>> removedBodies_;   // Kept alive until the callbacks are done
        std::vector<MobileBody*> mobiles_;
        std::vector<Contact> contacts_;          // Already notified
        std::vector<Contact> currentContacts_;
        float gravity_   = 9.81f;
        bool  notifying_ = false;
    };
}
