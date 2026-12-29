#pragma once

#include <cmath>
#include <cstdio>

#include <ethyn/ethyn.h>

#include "math/math3d.h"
#include "physics/simulation/world.h"

using namespace ethyn::physics;
using ethyn::BodySettings;
using ethyn::Box;
using ethyn::Capsule;
using ethyn::Quaternion;
using ethyn::Sphere;
using ethyn::Vector3;

inline constexpr float step = 1.0f / 60.0f;
inline int failures = 0;

inline void check(bool condition, const char* description, float measured = NAN)
{
    if (condition) return;
    ++failures;
    std::printf("FAILED: %s (measured %f)\n", description, measured);
}

inline void checkNear(float measured, float expected, float tolerance, const char* description)
{
    check(std::fabs(measured - expected) <= tolerance, description, measured);
}

inline void run(World& world, float seconds)
{
    const int steps = static_cast<int>(std::lround(seconds / step));
    for (int i = 0; i < steps; ++i) world.step(step);
}

inline constexpr float playerHeight = 1.8f;

inline MobileBody& addPlayer(World& world, Vector3 feet = {})
{
    const Capsule shape { playerHeight, 0.3f };
    const BodySettings settings { .mass = 70.0f, .stepHeight = 0.3f };
    return world.addMobile(shape, settings, feet + Vector3{ 0.0f, playerHeight * 0.5f, 0.0f });
}

inline Vector3 feet(const MobileBody& player)
{
    return player.position() - Vector3{ 0.0f, playerHeight * 0.5f, 0.0f };
}

inline void addFloor(World& world)
{
    world.addStatic(Box{ { 200.0f, 1.0f, 200.0f } }, { 0.0f, -0.5f, 0.0f });
}

// A ramp whose top face starts at x = 2, on the floor
inline void addRamp(World& world, float degrees)
{
    const float angle = ethyn::radians(degrees);
    const Vector3 center { 2.0f + 20.0f * std::cos(angle) + 0.5f * std::sin(angle),
                           20.0f * std::sin(angle) - 0.5f * std::cos(angle), 0.0f };
    world.addStatic(Box{ { 40.0f, 1.0f, 10.0f } }, center, Quaternion::fromEuler(0.0f, 0.0f, degrees));
}

inline void addStairs(World& world, float height, int count)
{
    for (int i = 0; i < count; ++i)
    {
        const float top = height * static_cast<float>(i + 1);
        world.addStatic(Box{ { 0.5f, top, 4.0f } }, { 2.25f + 0.5f * static_cast<float>(i), top * 0.5f, 0.0f });
    }
}
