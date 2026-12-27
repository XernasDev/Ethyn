#pragma once

#include <optional>
#include <utility>

#include <ethyn/ethyn.h>

#include "demo/shapes.h"

// Adds and removes blocks while the scene is running, where the mouse points.
class BlockBuilder : public ethyn::Module
{
public:
    explicit BlockBuilder(ethyn::Sound sound) : sound_(std::move(sound)) {}

    void onFixedUpdate(float) override
    {
        const bool placing  = ethyn::Input::hasPressed(ethyn::Key::MouseLeft);
        const bool removing = ethyn::Input::hasPressed(ethyn::Key::MouseRight);
        if (!placing && !removing) return;

        const auto hit = pointedSurface();
        if (!hit || hit->actor->get<ethyn::Character>()) return;

        if (placing)
            place(hit->point + hit->normal * 0.5f);
        else if (hit->actor->name() == blockName)
            remove(*hit->actor);
    }

private:
    static constexpr const char* blockName = "Placed block";

    std::optional<ethyn::RaycastHit> pointedSurface() const
    {
        const ethyn::Vector2 mouse = scene().render().toLocal(ethyn::Input::mousePosition());
        for (const ethyn::Camera* camera : scene().all<ethyn::Camera>())
        {
            if (!camera->active || camera->layer != 0) continue;

            const ethyn::Vector3 origin = camera->toWorld(mouse, 0.1f);
            return scene().physics().raycast(origin, camera->toWorld(mouse, 1.0f) - origin, 100.0f);
        }
        return std::nullopt;
    }

    void place(ethyn::Vector3 position)
    {
        addBlock(scene(), blockName, position, { 1.0f, 1.0f, 1.0f }, ethyn::colors::orange);
        sound_.play({ .volume = 0.5f, .pitch = 0.8f });
    }

    void remove(ethyn::Actor& block)
    {
        block.destroy();
        sound_.play({ .volume = 0.5f, .pitch = 0.5f });
    }

    ethyn::Sound sound_;
};
