#pragma once

#include <algorithm>
#include <cmath>

#include <ethyn/ethyn.h>

#include "demo/shapes.h"

// Two orbs colored by our own shader, test/assets/shaders/energy.glsl, each with its own values.

// Values can change at any time: the orb lights up when the player comes close.
class EnergyOrb : public ethyn::Module
{
public:
    void onStart() override
    {
        material_ = actor().get<ethyn::RenderingModule>()->material<ethyn::ShaderMaterial>();
        player_   = scene().find("Player");
    }

    void onUpdate(float dt) override
    {
        time_ += dt;
        material_->set("time", time_);
        material_->set("charge", std::clamp(1.0f - distanceToPlayer() / reach, 0.0f, 1.0f));
    }

private:
    static constexpr float reach = 5.0f;

    float distanceToPlayer() const
    {
        const ethyn::Vector3 gap = player_->transform.position - actor().transform.position;
        return std::hypot(gap.x, gap.y, gap.z);
    }

    ethyn::ShaderMaterial* material_ = nullptr;
    ethyn::Actor* player_ = nullptr;
    float time_ = 0.0f;
};

inline void addEnergyOrb(ethyn::Scene& scene, ethyn::Vector3 position, ethyn::Color glowColor, float bandCount)
{
    const ethyn::ShaderMaterial energy(ethyn::Shader::load(ETHYN_TEST_ASSETS "/shaders/energy.glsl"), {
        { "baseColor", ethyn::colors::darkGray },
        { "glowColor", glowColor },
        { "bandCount", bandCount },
    });

    ethyn::Actor& orb = scene.add("Energy orb");
    orb.transform.position = position;
    orb.add<ethyn::RenderingModule>(ethyn::Model::sphere(0.6f), energy);
    orb.add<ethyn::Body>(ethyn::Sphere{ 0.6f });
    orb.add<EnergyOrb>();
}

inline void addEnergyOrbs(ethyn::Scene& scene)
{
    addEnergyOrb(scene, { 4.0f, 0.6f, 5.0f }, ethyn::colors::skyBlue, 4.0f);
    addEnergyOrb(scene, { 7.0f, 0.6f, 5.0f }, ethyn::colors::orange, 8.0f);
    addSign(scene, "Custom shader", { 5.5f, 1.8f, 5.0f });
}
