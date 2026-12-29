#pragma once

#include <memory>
#include <optional>
#include <vector>

#include <ethyn/math/vector3.h>
#include <ethyn/physics/shape.h>

namespace ethyn
{
    namespace physics
    {
        class Body;
        class MobileBody;
        class World;
    }

    class Actor;
    class Module;
    struct BodySettings;

    struct RaycastHit
    {
        Actor*  actor = nullptr;
        Vector3 point;
        Vector3 normal;
        float   distance = 0.0f;
    };

    // The physics of one scene, see Scene::physics.
    class Physics
    {
    public:
        Physics(const Physics&) = delete;
        Physics& operator=(const Physics&) = delete;

        void setGravity(float gravity);
        float gravity() const;

        // Ignores triggers and any body that contains the origin.
        std::optional<RaycastHit> raycast(Vector3 origin, Vector3 direction, float maxDistance) const;

    private:
        friend class Actor;
        friend class Body;
        friend class Scene;
        friend class Trigger;

        struct Link
        {
            const Module*        module;
            Actor*               actor;
            physics::Body*       body;
            physics::MobileBody* mobile;   // The same one, null without a mass
        };

        Physics();
        ~Physics();

        physics::Body& addBody(const Module& module, Actor& actor, const Shape& shape);
        physics::Body& addTrigger(const Module& module, Actor& actor, const Shape& shape);
        physics::MobileBody& addMobileBody(const Module& module, Actor& actor, const Shape& shape, const BodySettings& settings);
        void link(const Module& module, Actor& actor, physics::Body& body, physics::MobileBody* mobile);
        void remove(const physics::Body& body);

        void step(float dt);
        void teleport(const Actor& actor);   // With its children
        void showTeleports();   // Draws the mobile bodies moved by hand at once, instead of gliding

        std::unique_ptr<physics::World> world_;
        std::vector<Link> links_;
    };
}
