#pragma once

#include <ethyn/ethyn.h>

inline void addLights(ethyn::Scene& scene)
{
    ethyn::Actor& lamp = scene.add("Lamp");
    lamp.transform.position = { 6.0f, 14.0f, 10.0f };
    lamp.add<ethyn::LightSource>();
}
