#pragma once

#include <cmath>
#include <utility>

#include <ethyn/ethyn.h>

#include "demo/shapes.h"

// A lift and a shuttle that carry the player and the crates, and a pad that throws them in the air.

class Lift : public ethyn::Module
{
public:
    explicit Lift(float height) : height_(height) {}

    void onStart() override { lowest_ = actor().transform.position.y; }

    void onFixedUpdate(float step) override
    {
        time_ += step;
        actor().transform.position.y = lowest_ + height_ * (0.5f - 0.5f * std::cos(time_));
    }

private:
    float height_;
    float lowest_ = 0.0f;
    float time_   = 0.0f;
};

class Shuttle : public ethyn::Module
{
public:
    explicit Shuttle(float distance) : distance_(distance) {}

    void onStart() override { middle_ = actor().transform.position.x; }

    void onFixedUpdate(float step) override
    {
        time_ += step;
        actor().transform.position.x = middle_ + distance_ * 0.5f * std::sin(time_ * 0.5f);
    }

private:
    float distance_;
    float middle_ = 0.0f;
    float time_   = 0.0f;
};

class JumpPad : public ethyn::Module
{
public:
    explicit JumpPad(ethyn::Sound sound) : sound_(std::move(sound)) {}

    void onContact(ethyn::Actor& other) override
    {
        other.get<ethyn::Body>()->setVelocity({ 0.0f, 9.0f, 0.0f });
        sound_.play({ .pitch = 0.7f });
    }

private:
    ethyn::Sound sound_;
};

inline void addLift(ethyn::Scene& scene)
{
    ethyn::Actor& lift = addBlock(scene, "Lift", { 8.0f, 0.1f, -5.0f }, { 3.0f, 0.2f, 3.0f }, ethyn::colors::skyBlue);
    lift.add<Lift>(3.0f);

    addSign(scene, "Lift", { 8.0f, 0.6f, -3.2f });
}

inline void addShuttle(ethyn::Scene& scene)
{
    ethyn::Actor& shuttle = addBlock(scene, "Shuttle", { 0.0f, 0.1f, 9.0f }, { 3.0f, 0.2f, 3.0f }, ethyn::colors::skyBlue);
    shuttle.add<Shuttle>(12.0f);
}

inline void addJumpPad(ethyn::Scene& scene, const ethyn::Sound& sound)
{
    ethyn::Actor& pad = scene.add("Jump pad");
    pad.transform.position = { -5.0f, 0.05f, 4.0f };
    pad.transform.scale    = { 1.5f, 0.1f, 1.5f };
    pad.add<ethyn::RenderingModule>(ethyn::Model::cube(1.0f), lit(ethyn::colors::magenta));
    pad.add<ethyn::Trigger>(ethyn::Box{});
    pad.add<JumpPad>(sound);

    addSign(scene, "Jump!", { -5.0f, 1.2f, 4.0f });
}

inline void addMachines(ethyn::Scene& scene, const ethyn::Sound& sound)
{
    addLift(scene);
    addShuttle(scene);
    addJumpPad(scene, sound);
}
