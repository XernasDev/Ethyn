#pragma once

#include <cmath>

#include <ethyn/ethyn.h>

#include "demo/shapes.h"

// A computer whose screen displays another scene, through our own shader, test/assets/shaders/old_screen.glsl.

class ScreenSaver : public ethyn::Module
{
public:
    explicit ScreenSaver(ethyn::Vector2 area) : area_(area) {}

    void onUpdate(float dt) override
    {
        time_ += dt;
        actor().transform.position = { area_.x * (0.5f + 0.35f * std::sin(time_ * 0.9f)),
                                       area_.y * (0.5f + 0.35f * std::sin(time_ * 1.3f)), 0.0f };
    }

private:
    ethyn::Vector2 area_;
    float time_ = 0.0f;
};

class DesktopScene : public ethyn::Scene
{
public:
    void onAttach(ethyn::Render& render) override
    {
        const ethyn::Vector2 size { static_cast<float>(render.width()), static_cast<float>(render.height()) };

        add("Camera").add<ethyn::Camera>(ethyn::Projection::screen());

        ethyn::Actor& logo = add("Logo");
        logo.add<ethyn::RenderingModule>(ethyn::Model::roundedRectangle(170.0f, 70.0f, 16.0f), ethyn::ColorMaterial(ethyn::colors::orange));
        logo.add<ScreenSaver>(size);

        ethyn::Actor& name = logo.addChild("Name");
        name.transform.position.z = 1.0f;
        name.add<ethyn::Text>("Ethyn", 48.0f, ethyn::colors::white);
    }
};

inline void addComputer(ethyn::Scene& scene)
{
    // Not kept anywhere: the screen uses its texture, which is enough to keep it running.
    ethyn::Render desktop(480, 360);
    desktop.setClearColor(ethyn::colors::darkBlue);
    desktop.setScene<DesktopScene>();
    desktop.setMaterial(ethyn::ShaderMaterial(ethyn::Shader::load(ETHYN_TEST_ASSETS "/shaders/old_screen.glsl").value(), {
        { "lineCount", 60.0f },
    }));

    addBlock(scene, "Computer", { -0.5f, 1.0f, -4.0f }, { 2.8f, 2.0f, 0.6f }, ethyn::colors::beige);

    ethyn::Actor& screen = scene.add("Screen");
    screen.transform.position = { -0.5f, 1.05f, -3.69f };
    screen.add<ethyn::RenderingModule>(ethyn::Model::rectangle(2.4f, 1.8f), ethyn::TextureMaterial(desktop.texture()));

    addSign(scene, "Another scene", { -0.5f, 2.5f, -4.0f });
}
