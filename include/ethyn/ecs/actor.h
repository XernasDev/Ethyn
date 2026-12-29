#pragma once

#include <concepts>
#include <cstddef>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <utility>
#include <vector>

#include <ethyn/ecs/module.h>
#include <ethyn/math/transform.h>

namespace ethyn
{
    class Scene;

    class Actor
    {
    public:
        Actor(const Actor&) = delete;
        Actor& operator=(const Actor&) = delete;

        template <std::derived_from<Module> T, class... Args>
        T& add(Args&&... args)
        {
            for (const auto& module : modules_)
            {
                const Module& existing = *module;
                if (typeid(existing) == typeid(T))
                    throw std::logic_error("ethyn::Actor: '" + name_ + "' already has this module");
            }

            auto module = std::make_unique<T>(std::forward<Args>(args)...);
            T& ref = *module;
            attach(std::move(module));
            return ref;
        }

        template <class T>
        T* get() const
        {
            for (const auto& module : modules_)
                if (T* match = dynamic_cast<T*>(module.get())) return match;
            return nullptr;
        }

        Actor& addChild(std::string name);
        Actor* parent() const;
        Scene& scene() const { return scene_; }
        const std::string& name() const { return name_; }

        Transform worldTransform() const;
        Transform smoothTransform() const;   // Where the actor is drawn in the world, between two fixed steps
        int worldLayer() const;

        void teleport(Vector3 position);   // Shows it there at once, while a changed transform.position glides

        void destroy() { destroyed_ = true; }   // Removed with its children once the current update is over

        Transform transform;   // Relative to the parent
        int layer = 0;         // Drawn by the camera of the same layer, 0 follows the parent

    private:
        friend class Physics;
        friend class Scene;

        Actor(Scene& scene, Actor* parent, std::string name);

        void attach(std::unique_ptr<Module> module);
        Actor* find(const std::string& name);

        void start();
        void stop();
        void input(bool paused);
        void beginStep();
        void fixedUpdate(float step);
        void endStep();
        void glideFrom(Vector3 position);   // Changes where the last step started
        void update(float dt, bool paused);
        void notifyContact(Actor& other);
        void notifySeparation(Actor& other);
        void removeDestroyed();

        template <class Call>
        void forEachOwnModule(const Call& call);   // Started and active ones

        template <class Call>
        void forEachRunningModule(const Call& call);

        template <class T>
        void collect(std::vector<T*>& matches) const
        {
            if (destroyed_) return;

            for (const auto& module : modules_)
                if (T* match = dynamic_cast<T*>(module.get())) matches.push_back(match);
            for (const auto& child : children_)
                child->collect(matches);
        }

        Scene& scene_;
        Actor* parent_;
        std::string name_;
        std::vector<std::unique_ptr<Module>> modules_;
        std::vector<std::unique_ptr<Actor>> children_;
        std::optional<Transform> transformBeforeStep_;   // Empty until the first whole step
        Transform transformAfterStep_;
        bool destroyed_ = false;
    };
}
