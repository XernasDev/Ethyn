#pragma once

#include <utility>

#include <ethyn/ethyn.h>

#include "demo/player/look_around.h"

// Two cameras on the same layer: only one is active at a time.

class CameraSwitch : public ethyn::Module
{
public:
    CameraSwitch(ethyn::Camera& follow, ethyn::Camera& map)
        : follow_(follow), map_(map)
    {
    }

    void onInput() override
    {
        if (ethyn::Input::hasPressed(ethyn::Key::Tab)) std::swap(follow_.active, map_.active);
    }

private:
    ethyn::Camera& follow_;
    ethyn::Camera& map_;
};

// A child of the player, so it moves with them.
inline ethyn::Camera& addFollowCamera(ethyn::Actor& player)
{
    ethyn::Actor& follow = player.addChild("Follow camera");
    follow.transform.position = { 0.0f, 5.0f, 8.0f };
    follow.transform.lookAt({ 0.0f, 1.0f, 0.0f });
    return follow.add<ethyn::Camera>(ethyn::Projection::perspective(60.0f));
}

inline ethyn::Camera& addMapCamera(ethyn::Scene& scene)
{
    ethyn::Actor& map = scene.add("Map camera");
    map.transform.position.y = 30.0f;
    map.transform.rotation   = ethyn::Quaternion::fromEuler(-90.0f, 0.0f, 0.0f);
    return map.add<ethyn::Camera>(ethyn::Projection::orthographic(26.0f));
}

inline void addCameras(ethyn::Scene& scene, ethyn::Actor& player)
{
    ethyn::Camera& followCamera = addFollowCamera(player);
    ethyn::Camera& mapCamera    = addMapCamera(scene);
    mapCamera.active = false;

    player.add<CameraSwitch>(followCamera, mapCamera);
    player.add<LookAround>(followCamera.actor());
}
