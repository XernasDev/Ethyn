#pragma once

#include <algorithm>
#include <cmath>
#include <numbers>

#include <ethyn/ethyn.h>

// Turns the player with the mouse, while its middle button is held, or with the right stick of a gamepad.
// The camera is their child, so it turns with them. The wheel changes its distance.
class LookAround : public ethyn::Module
{
public:
    explicit LookAround(ethyn::Actor& camera) : camera_(camera), cameraPosition_(camera.transform.position) {}

    void onUpdate(float dt) override
    {
        if (ethyn::Input::hasPressed(ethyn::Key::MouseMiddle)) ethyn::Input::setCursor(ethyn::Cursor::Locked);
        if (ethyn::Input::hasReleased(ethyn::Key::MouseMiddle)) ethyn::Input::setCursor(ethyn::Cursor::Visible);

        if (ethyn::Input::isPressing(ethyn::Key::MouseMiddle))
            angle_ -= ethyn::Input::mouseMovement().x * degreesPerPixel;
        angle_ -= ethyn::Input::rightStick().x * degreesPerSecond * dt;
        actor().transform.rotation = ethyn::Quaternion::fromEuler(0.0f, angle_, 0.0f);

        distance_ = std::clamp(distance_ - ethyn::Input::mouseScroll() * 0.1f, 0.4f, 1.5f);
        camera_.transform.position = cameraPosition_ * distance_;
    }

    // From the point of view of the player to the world
    ethyn::Vector3 toWorld(ethyn::Vector3 direction) const
    {
        const float radians = angle_ * std::numbers::pi_v<float> / 180.0f;
        const ethyn::Vector3 right { std::cos(radians), 0.0f, -std::sin(radians) };
        const ethyn::Vector3 back  { std::sin(radians), 0.0f,  std::cos(radians) };
        return right * direction.x + back * direction.z;
    }

private:
    static constexpr float degreesPerPixel  = 0.2f;
    static constexpr float degreesPerSecond = 150.0f;

    ethyn::Actor& camera_;
    ethyn::Vector3 cameraPosition_;
    float distance_ = 1.0f;   // Relative to the first one
    float angle_    = 0.0f;
};
