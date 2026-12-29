#pragma once

#include <ethyn/ethyn.h>

#include "demo/shapes.h"

// Everything that only has to be there: the ground, the obstacles and a planet with its moon.

class Spin : public ethyn::Module
{
public:
    explicit Spin(float degreesPerSecond) : speed_(degreesPerSecond) {}

    void onUpdate(float dt) override
    {
        angle_ += speed_ * dt;
        actor().transform.rotation = ethyn::Quaternion::fromEuler(0.0f, angle_, 0.0f);
    }

private:
    float speed_;
    float angle_ = 0.0f;
};

inline void addGround(ethyn::Scene& scene)
{
    const ethyn::Texture grass = ethyn::Texture::load(ETHYN_TEST_ASSETS "/textures/grass.png", { .repeat = true, .mipmaps = true }).value();

    ethyn::TextureMaterial lawn(grass, ethyn::Shader::lit());
    lawn.repeat = { 12.0f, 12.0f };

    ethyn::Actor& ground = scene.add("Ground");
    ground.transform.position = { 0.0f, -0.5f, 0.0f };
    ground.transform.scale    = { 24.0f, 1.0f, 24.0f };
    ground.add<ethyn::RenderingModule>(ethyn::Model::cube(1.0f), lawn);
    ground.add<ethyn::Body>(ethyn::Box{});
}

// The character can climb the first one only.
inline void addSlopes(ethyn::Scene& scene)
{
    const ethyn::Vector3 size { 3.0f, 0.4f, 6.0f };
    addBlock(scene, "Slope", { -4.0f, 0.5f, -4.0f }, size, ethyn::colors::beige, 30.0f);
    addBlock(scene, "Steep slope", { -8.0f, 1.0f, -4.0f }, size, ethyn::colors::maroon, 60.0f);
    addSign(scene, "Too steep", { -8.0f, 3.4f, -4.0f });
}

inline void addStairs(ethyn::Scene& scene)
{
    constexpr int   stepCount  = 6;
    constexpr float stepHeight = 0.25f;
    constexpr float stepDepth  = 0.5f;

    for (int i = 0; i < stepCount; ++i)
    {
        const float height = stepHeight * static_cast<float>(i + 1);
        const float z      = -2.0f - stepDepth * static_cast<float>(i);
        addBlock(scene, "Step", { 3.0f, height * 0.5f, z }, { 3.0f, height, stepDepth }, ethyn::colors::gray);
    }
    addBlock(scene, "Landing", { 3.0f, 0.75f, -6.25f }, { 3.0f, 1.5f, 3.0f }, ethyn::colors::darkGray);
}

// The moon is a child of the planet, so it turns with it.
inline void addPlanet(ethyn::Scene& scene)
{
    ethyn::Actor& planet = scene.add("Planet");
    planet.transform.position = { 0.0f, 4.5f, -9.0f };
    planet.add<ethyn::RenderingModule>(ethyn::Model::sphere(1.0f), lit(ethyn::colors::yellow));
    planet.add<ethyn::Body>(ethyn::Sphere{ 1.0f });
    planet.add<Spin>(60.0f);

    ethyn::Actor& moon = planet.addChild("Moon");
    moon.transform.position.x = 1.9f;
    moon.add<ethyn::RenderingModule>(ethyn::Model::sphere(0.3f), lit(ethyn::colors::lightGray));
}

inline void addLandscape(ethyn::Scene& scene)
{
    addGround(scene);
    addSlopes(scene);
    addStairs(scene);
    addPlanet(scene);
}
