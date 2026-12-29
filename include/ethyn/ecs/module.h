#pragma once

namespace ethyn
{
    class Actor;
    class Scene;

    class Module
    {
    public:
        Module() = default;
        virtual ~Module() = default;

        Module(const Module&) = delete;
        Module& operator=(const Module&) = delete;

        virtual void onStart() {}   // The scene is running and every module added so far is reachable

        virtual void onInput() {}

        virtual void onFixedUpdate(float) {}

        virtual void onUpdate(float) {}

        virtual void onContact(Actor&) {}    // Needs a Body, a Trigger or a Character on the same actor

        virtual void onSeparate(Actor&) {}

        virtual void onStop() {}

        Actor& actor() const { return *actor_; }   // Not available in the constructor
        Scene& scene() const;

        bool active = true;
        bool runsWhenPaused = false;   // Keeps calling onInput and onUpdate while the Render is paused

    private:
        friend class Actor;

        Actor* actor_ = nullptr;
        bool started_ = false;
    };
}
