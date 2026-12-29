#pragma once

#include <memory>
#include <string>
#include <vector>

#include <ethyn/ecs/actor.h>
#include <ethyn/physics/physics.h>

namespace ethyn
{
    class Render;

    class Scene
    {
    public:
        Scene();
        virtual ~Scene();

        Scene(const Scene&) = delete;
        Scene& operator=(const Scene&) = delete;

        virtual void onAttach(Render&) {}

        virtual void fixedUpdate(float) {}   // Constant step, zero or more times per frame, after the modules

        virtual void update(float) {}        // Once per frame, after the modules

        virtual void onResize(int, int) {}

        Actor& add(std::string name);
        Actor* find(const std::string& name) const;

        template <class T>
        std::vector<T*> all() const
        {
            std::vector<T*> matches;
            root_->collect(matches);
            return matches;
        }

        Render& render() const { return *render_; }   // Not available in the constructor

        Physics& physics() { return physics_; }
        const Physics& physics() const { return physics_; }

        float ambientLight = 0.25f;

    private:
        friend class Actor;
        friend class Render;

        void attach(Render& render);
        void stop();
        void runFixedUpdate(float step);
        void runUpdate(float dt);

        Render* render_ = nullptr;
        Physics physics_;                // Outlives the actors, whose modules use it in onStop
        std::unique_ptr<Actor> root_;
        float stepFraction_ = 0.0f;      // Kept while the render is paused
    };
}
