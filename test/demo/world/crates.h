#pragma once

#include <ethyn/ethyn.h>

#include "demo/shapes.h"

// Crates that fall, pile up and get pushed. The heavier they are, the more they slow the player down.

inline void addCrate(ethyn::Scene& scene, ethyn::Vector3 position, float mass, ethyn::Color color)
{
    ethyn::Actor& crate = scene.add("Crate");
    crate.transform.position = position;
    crate.add<ethyn::RenderingModule>(ethyn::Model::cube(1.0f), lit(color));
    crate.add<ethyn::Body>(ethyn::Box{}, ethyn::BodySettings{ .mass = mass });
}

inline void addCrates(ethyn::Scene& scene)
{
    for (int i = 0; i < 3; ++i)
        addCrate(scene, { 9.0f, 1.0f + 1.5f * static_cast<float>(i), 1.0f }, 20.0f, ethyn::colors::beige);
    addCrate(scene, { 5.0f, 0.5f, 1.0f }, 20.0f, ethyn::colors::beige);

    addCrate(scene, { -1.0f, 0.5f, 0.5f }, 200.0f, ethyn::colors::maroon);
    addSign(scene, "Heavy", { -1.0f, 1.5f, 0.5f });
}
