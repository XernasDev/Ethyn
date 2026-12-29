#pragma once

#include <cmath>
#include <utility>

#include <ethyn/ethyn.h>

#include "demo/shapes.h"

// A ball heard from where it bounces: on the left or on the right, and louder up close.

class BouncingBall : public ethyn::Module
{
public:
    explicit BouncingBall(ethyn::Sound sound) : sound_(std::move(sound)) {}

    void onStart() override { ground_ = actor().transform.position.y; }

    void onUpdate(float dt) override
    {
        time_ += dt;
        if (time_ >= bounceDuration)
        {
            time_ = std::fmod(time_, bounceDuration);
            actor().get<ethyn::SoundSource>()->play(sound_, { .pitch = 0.8f });
        }

        const float progress = time_ / bounceDuration;
        actor().transform.position.y = ground_ + 4.0f * bounceHeight * progress * (1.0f - progress);
    }

private:
    static constexpr float bounceDuration = 1.2f;
    static constexpr float bounceHeight   = 1.8f;

    ethyn::Sound sound_;
    float ground_ = 0.0f;
    float time_   = 0.0f;
};

inline void addBouncingBall(ethyn::Scene& scene, const ethyn::Sound& sound)
{
    ethyn::Actor& ball = scene.add("Bouncing ball");
    ball.transform.position = { -9.0f, 0.4f, 1.5f };
    ball.add<ethyn::RenderingModule>(ethyn::Model::sphere(0.4f), lit(ethyn::colors::orange));
    ball.add<ethyn::SoundSource>(18.0f);
    ball.add<BouncingBall>(sound);

    addSign(scene, "3D sound", { -9.0f, 3.2f, 1.5f });
}
