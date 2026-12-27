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
        class Character;
        class World;
    }

    class Actor;
    class Module;
    struct CharacterSettings;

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
        friend class Body;
        friend class Character;
        friend class Scene;
        friend class Trigger;

        struct Link
        {
            const Module*       module;
            Actor*              actor;
            physics::Body*      body;
            physics::Character* character;   // Null for bodies and triggers
        };

        Physics();
        ~Physics();

        physics::Body& addBody(const Module& module, Actor& actor, const Shape& shape);
        physics::Body& addTrigger(const Module& module, Actor& actor, const Shape& shape);
        physics::Character& addCharacter(const Module& module, Actor& actor, const CharacterSettings& settings);
        void link(const Module& module, Actor& actor, physics::Body& body, physics::Character* character);
        void remove(const physics::Body& body);

        void step(float dt);
        void setStepFraction(float fraction) { stepFraction_ = fraction; }
        Vector3 smoothPosition(const physics::Character& character, Vector3 actorPosition) const;

        std::unique_ptr<physics::World> world_;
        std::vector<Link> links_;
        float stepFraction_ = 0.0f;
    };
}
