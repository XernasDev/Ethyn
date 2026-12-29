#include <ethyn/ecs/actor.h>

#include <ethyn/ecs/scene.h>

#include "math/math3d.h"

namespace ethyn
{
    namespace
    {
        Transform combine(const Transform& parent, const Transform& child)
        {
            const Vector3 scaled { parent.scale.x * child.position.x,
                                   parent.scale.y * child.position.y,
                                   parent.scale.z * child.position.z };

            return { parent.position + rotate(scaled, parent.rotation),
                     parent.rotation * child.rotation,
                     { parent.scale.x * child.scale.x,
                       parent.scale.y * child.scale.y,
                       parent.scale.z * child.scale.z } };
        }

        // A value changed since the last step is already where it should be drawn.
        template <class Value>
        Value smooth(Value before, Value after, Value current, float fraction)
        {
            const bool changedSince = !isSame(current, after);
            return changedSince || isSame(before, after) ? current : interpolate(before, after, fraction);
        }
    }

    Actor::Actor(Scene& scene, Actor* parent, std::string name)
        : scene_(scene), parent_(parent), name_(std::move(name))
    {
    }

    void Actor::attach(std::unique_ptr<Module> module)
    {
        module->actor_ = this;
        modules_.push_back(std::move(module));
    }

    Actor& Actor::addChild(std::string name)
    {
        children_.push_back(std::unique_ptr<Actor>(new Actor(scene_, this, std::move(name))));
        return *children_.back();
    }

    Actor* Actor::parent() const
    {
        const bool atSceneRoot = !parent_ || !parent_->parent_;
        return atSceneRoot ? nullptr : parent_;
    }

    Transform Actor::worldTransform() const
    {
        return parent_ ? combine(parent_->worldTransform(), transform) : transform;
    }

    Transform Actor::smoothTransform() const
    {
        Transform smoothed = transform;
        if (transformBeforeStep_)
        {
            const Transform& before = *transformBeforeStep_;
            const Transform& after  = transformAfterStep_;
            const float fraction    = scene_.stepFraction_;

            smoothed.position = smooth(before.position, after.position, transform.position, fraction);
            smoothed.rotation = smooth(before.rotation, after.rotation, transform.rotation, fraction);
            smoothed.scale    = smooth(before.scale, after.scale, transform.scale, fraction);
        }
        return parent_ ? combine(parent_->smoothTransform(), smoothed) : smoothed;
    }

    void Actor::teleport(Vector3 position)
    {
        transform.position = position;
        glideFrom(position);
        scene_.physics_.teleport(*this);
    }

    int Actor::worldLayer() const
    {
        return layer == 0 && parent_ ? parent_->worldLayer() : layer;
    }

    Actor* Actor::find(const std::string& name)
    {
        for (const auto& child : children_)
        {
            if (child->destroyed_) continue;
            if (child->name_ == name) return child.get();
            if (Actor* match = child->find(name)) return match;
        }
        return nullptr;
    }

    // Modules and children can be added while these loops run, hence the indices.

    void Actor::start()
    {
        if (destroyed_) return;

        for (std::size_t i = 0; i < modules_.size(); ++i)
        {
            if (modules_[i]->started_) continue;
            modules_[i]->started_ = true;
            modules_[i]->onStart();
        }
        for (std::size_t i = 0; i < children_.size(); ++i)
            children_[i]->start();
    }

    void Actor::stop()
    {
        for (std::size_t i = 0; i < children_.size(); ++i)
            children_[i]->stop();
        for (std::size_t i = 0; i < modules_.size(); ++i)
        {
            if (!modules_[i]->started_) continue;
            modules_[i]->started_ = false;
            modules_[i]->onStop();
        }
    }

    template <class Call>
    void Actor::forEachOwnModule(const Call& call)
    {
        for (std::size_t i = 0; i < modules_.size() && !destroyed_; ++i)
            if (modules_[i]->started_ && modules_[i]->active)
                call(*modules_[i]);
    }

    template <class Call>
    void Actor::forEachRunningModule(const Call& call)
    {
        forEachOwnModule(call);
        for (std::size_t i = 0; i < children_.size() && !destroyed_; ++i)
            children_[i]->forEachRunningModule(call);
    }

    void Actor::input(bool paused)
    {
        forEachRunningModule([paused](Module& module)
        {
            if (!paused || module.runsWhenPaused) module.onInput();
        });
    }

    void Actor::beginStep()
    {
        transformBeforeStep_ = transform;
        for (const auto& child : children_)
            child->beginStep();
    }

    void Actor::fixedUpdate(float step)
    {
        forEachRunningModule([step](Module& module) { module.onFixedUpdate(step); });
    }

    void Actor::endStep()
    {
        transformAfterStep_ = transform;
        for (const auto& child : children_)
            child->endStep();
    }

    void Actor::glideFrom(Vector3 position)
    {
        if (transformBeforeStep_) transformBeforeStep_->position = position;
    }

    void Actor::update(float dt, bool paused)
    {
        forEachRunningModule([dt, paused](Module& module)
        {
            if (!paused || module.runsWhenPaused) module.onUpdate(dt);
        });
    }

    void Actor::notifyContact(Actor& other)
    {
        forEachOwnModule([&other](Module& module) { module.onContact(other); });
    }

    void Actor::notifySeparation(Actor& other)
    {
        forEachOwnModule([&other](Module& module) { module.onSeparate(other); });
    }

    void Actor::removeDestroyed()
    {
        for (std::size_t i = 0; i < children_.size();)
        {
            if (!children_[i]->destroyed_)
            {
                children_[i++]->removeDestroyed();
                continue;
            }
            const std::unique_ptr<Actor> removed = std::move(children_[i]);
            children_.erase(children_.begin() + static_cast<std::ptrdiff_t>(i));
            removed->stop();
        }
    }
}
