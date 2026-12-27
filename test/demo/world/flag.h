#pragma once

#include <ethyn/ethyn.h>

#include "demo/shapes.h"

// A flag at the top of the stairs, bent by our own vertex shader, test/assets/shaders/wave_vertex.glsl.

class Wave : public ethyn::Module
{
public:
    void onUpdate(float dt) override
    {
        time_ += dt;
        actor().get<ethyn::RenderingModule>()->material<ethyn::ShaderMaterial>()->set("time", time_);
    }

private:
    float time_ = 0.0f;
};

inline void addFlag(ethyn::Scene& scene)
{
    addBlock(scene, "Flag pole", { 4.2f, 3.0f, -7.4f }, { 0.1f, 3.0f, 0.1f }, ethyn::colors::lightGray);

    // The colors stay those of the engine, only the vertices move.
    const ethyn::ShaderMaterial wave(ethyn::Shader::lit().withVertex(ETHYN_TEST_ASSETS "/shaders/wave_vertex.glsl").value(), {
        { "baseColor", ethyn::colors::red },
        { "waveHeight", 0.2f },
    });

    ethyn::Actor& flag = scene.add("Flag");
    flag.transform.position = { 5.25f, 3.9f, -7.4f };
    flag.transform.rotation = ethyn::Quaternion::fromEuler(90.0f, 0.0f, 0.0f);
    flag.add<ethyn::RenderingModule>(ethyn::Model::plane(2.0f, 1.2f, 32), wave);
    flag.add<Wave>();
}
