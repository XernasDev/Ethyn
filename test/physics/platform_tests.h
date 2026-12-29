#pragma once

#include <cmath>

#include "physics/checks.h"
#include "physics/crate_tests.h"

inline constexpr Vector3 platformSize { 6.0f, 0.5f, 6.0f };

inline void testPlatformCarries()
{
    for (const Vector3 velocity : { Vector3{ 3.0f, 0.0f, 0.0f }, Vector3{ 0.0f, 20.0f, 0.0f }, Vector3{ -8.0f, 5.0f, 8.0f }, Vector3{ 2.0f, -20.0f, 0.0f } })
    {
        World world;
        Body& platform = world.addStatic(Box{ platformSize }, { 0.0f, -0.25f, 0.0f });
        MobileBody& player = addPlayer(world, { 1.0f, 0.0f, 0.0f });
        MobileBody& crate = addCrate(world, { -1.0f, 0.5f, 0.0f });
        MobileBody& above = addCrate(world, { -1.0f, 1.5f, 0.0f });
        run(world, 0.1f);

        const Vector3 start = platform.position();
        for (int i = 0; i < 120; ++i)
        {
            platform.setPosition(platform.position() + velocity * step);
            world.step(step);
        }
        const Vector3 travel = platform.position() - start;
        checkNear(ethyn::length(feet(player) - travel - Vector3{ 1.0f, 0.0f, 0.0f }), 0.0f, 0.01f, "a platform carries the player");
        checkNear(ethyn::length(crate.position() - travel - Vector3{ -1.0f, 0.5f, 0.0f }), 0.0f, 0.01f, "a platform carries a crate");
        checkNear(ethyn::length(above.position() - travel - Vector3{ -1.0f, 1.5f, 0.0f }), 0.0f, 0.01f, "a platform carries a stack");
        checkNear(ethyn::length(player.velocity()), 0.0f, 0.01f, "the velocity is relative to the platform");
        check(player.isGrounded(), "stays grounded on a platform");
    }
}

inline void testWalkOnPlatform()
{
    World world;
    Body& platform = world.addStatic(Box{ platformSize }, { 0.0f, -0.25f, 0.0f });
    MobileBody& player = addPlayer(world);
    run(world, 0.1f);
    player.walk({ 0.0f, 0.0f, 2.0f });
    for (int i = 0; i < 60; ++i)
    {
        platform.setPosition(platform.position() + Vector3{ 3.0f * step, 0.0f, 0.0f });
        world.step(step);
    }
    checkNear(feet(player).x, 3.0f, 0.01f, "is carried while walking");
    checkNear(feet(player).z, 2.0f, 0.01f, "walks normally on a platform");
}

inline void testTurningPlatform()
{
    World world;
    Body& platform = world.addStatic(Box{ platformSize }, { 0.0f, -0.25f, 0.0f });
    MobileBody& player = addPlayer(world, { 2.0f, 0.0f, 0.0f });
    run(world, 0.1f);
    for (int i = 1; i <= 90; ++i)
    {
        platform.setTransform({ platform.position(), Quaternion::fromEuler(0.0f, static_cast<float>(i), 0.0f), { 1.0f, 1.0f, 1.0f } });
        world.step(step);
    }
    checkNear(feet(player).z, -2.0f, 0.02f, "a turning platform takes the player around");
}

inline void testJumpFromPlatform()
{
    World world;
    Body& platform = world.addStatic(Box{ platformSize }, { 0.0f, -0.25f, 0.0f });
    MobileBody& player = addPlayer(world);
    run(world, 0.1f);
    player.jump(1.2f);
    float top = 0.0f;
    for (int i = 0; i < 90; ++i)
    {
        platform.setPosition(platform.position() + Vector3{ 3.0f * step, 0.0f, 0.0f });
        world.step(step);
        top = std::fmax(top, feet(player).y);
    }
    checkNear(top, 1.2f, 0.01f, "jumps as high from a platform");
    checkNear(feet(player).x, 4.5f, 0.06f, "lands where it jumped from on a platform");
}

inline void testPlatformPushes()
{
    World world;
    addFloor(world);
    Body& pusher = world.addStatic(Box{ { 1.0f, 2.0f, 4.0f } }, { -3.0f, 1.0f, 0.0f });
    MobileBody& crate = addCrate(world, { 0.0f, 0.5f, 0.0f });
    MobileBody& player = addPlayer(world, { 0.0f, 0.0f, 1.5f });
    for (int i = 0; i < 120; ++i)
    {
        pusher.setPosition(pusher.position() + Vector3{ 2.0f * step, 0.0f, 0.0f });
        world.step(step);
    }
    checkNear(crate.position().x, 2.0f, 0.002f, "a moving wall pushes a crate");
    checkNear(feet(player).x, 1.8f, 0.002f, "a moving wall pushes the player");
}

inline void testTeleportedPlatform()
{
    World world;
    addFloor(world);
    Body& platform = world.addStatic(Box{ platformSize }, { 0.0f, 2.75f, 0.0f });
    MobileBody& player = addPlayer(world, { 0.0f, 3.0f, 0.0f });
    run(world, 0.1f);
    platform.teleport({ { 50.0f, 2.75f, 0.0f } });
    run(world, 2.0f);
    checkNear(feet(player).x, 0.0f, 0.001f, "a teleported platform leaves the player behind");
    checkNear(feet(player).y, 0.0f, 0.001f, "falls when its platform is teleported");
}

inline void testRemoveSupport()
{
    World world;
    addFloor(world);
    Body& platform = world.addStatic(Box{ platformSize }, { 0.0f, 2.75f, 0.0f });
    MobileBody& player = addPlayer(world, { 0.0f, 3.0f, 0.0f });
    run(world, 0.1f);
    world.remove(platform);
    run(world, 2.0f);
    checkNear(feet(player).y, 0.0f, 0.001f, "falls when its platform is removed");
}
