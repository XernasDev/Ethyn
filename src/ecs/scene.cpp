#include <ethyn/ecs/scene.h>

#include <utility>

#include <ethyn/rendering/render.h>

#include "core/fixed_step_time.h"

namespace ethyn
{
    Scene::Scene()
        : root_(new Actor(*this, nullptr, "root"))
    {
    }

    Scene::~Scene()
    {
        stop();
    }

    void Scene::attach(Render& render)
    {
        render_ = &render;
        onAttach(render);
        root_->start();
    }

    void Scene::stop()
    {
        root_->stop();
    }

    Actor& Scene::add(std::string name)
    {
        return root_->addChild(std::move(name));
    }

    Actor* Scene::find(const std::string& name) const
    {
        return root_->find(name);
    }

    void Scene::runFixedUpdate(float step)
    {
        root_->start();
        root_->beginStep();
        root_->fixedUpdate(step);
        physics_.step(step);
        fixedUpdate(step);
        physics_.showTeleports();
        root_->endStep();
        root_->removeDestroyed();
    }

    void Scene::runUpdate(float dt)
    {
        const bool paused = render_->isPaused();   // Changed by a module, it only counts from the next frame

        if (!paused) stepFraction_ = fixed_step_time::fraction();
        root_->start();
        root_->input(paused);
        root_->update(dt, paused);
        if (!paused) update(dt);
        root_->removeDestroyed();
        root_->start();   // Actors added during this update are drawn right away
    }
}
