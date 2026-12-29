#pragma once

#include "physics/checks.h"

inline void testWalls()
{
    World world;
    addFloor(world);
    world.addStatic(Box{ { 1.0f, 4.0f, 50.0f } }, { 3.0f, 2.0f, 0.0f });
    world.addStatic(Box{ { 50.0f, 4.0f, 1.0f } }, { 0.0f, 2.0f, 6.0f });
    MobileBody& player = addPlayer(world);
    run(world, 0.1f);
    player.walk({ 3.0f, 0.0f, 3.0f });
    run(world, 1.5f);
    checkNear(feet(player).x, 2.2f, 0.001f, "stops against a wall");
    checkNear(feet(player).z, 4.5f, 0.05f, "slides along a wall");
    run(world, 2.0f);
    checkNear(feet(player).z, 5.2f, 0.001f, "stops in a corner");
    checkNear(feet(player).y, 0.0f, 0.001f, "stays on the floor in a corner");
}

inline void testGroove()
{
    World world;
    world.addStatic(Box{ { 20.0f, 1.0f, 10.0f } }, { -5.0f, 8.0f, 0.0f }, Quaternion::fromEuler(0.0f, 0.0f, -60.0f));
    world.addStatic(Box{ { 20.0f, 1.0f, 10.0f } }, {  5.0f, 8.0f, 0.0f }, Quaternion::fromEuler(0.0f, 0.0f,  60.0f));
    MobileBody& player = addPlayer(world, { 0.5f, 6.0f, 0.0f });
    run(world, 3.0f);
    const float bottom = feet(player).y;
    check(player.isGrounded(), "can still jump when wedged between steep slopes");
    player.jump(1.2f);
    run(world, 0.2f);
    check(feet(player).y > bottom + 0.3f, "jumps out of a groove", feet(player).y - bottom);
}

inline void testRoundObstacles()
{
    World world;
    addFloor(world);
    world.addStatic(Sphere{ 1.0f }, { 3.0f, 1.0f, 0.0f });
    world.addStatic(Capsule{ 3.0f, 0.5f }, { 0.0f, 1.5f, 3.0f });
    MobileBody& player = addPlayer(world);
    run(world, 0.1f);
    player.walk({ 3.0f, 0.0f, 0.0f });
    run(world, 1.0f);
    checkNear(feet(player).x, 1.7f, 0.01f, "stops against a sphere");
    player.walk({ -1.0f, 0.0f, 0.0f });
    run(world, feet(player).x);
    player.walk({ 0.0f, 0.0f, 3.0f });
    run(world, 1.0f);
    check(ethyn::length(ethyn::horizontal(feet(player) - Vector3{ 0.0f, 0.0f, 3.0f })) > 0.799f, "never enters a capsule");
}

inline void testCharactersCollide()
{
    World world;
    addFloor(world);
    MobileBody& left = addPlayer(world, { -2.0f, 0.0f, 0.0f });
    MobileBody& right = addPlayer(world, { 2.0f, 0.0f, 0.0f });
    int contacts = 0;
    left.onContact = [&](Body& other) { if (&other == &right) ++contacts; };
    run(world, 0.1f);
    left.walk({ 3.0f, 0.0f, 0.0f });
    right.walk({ -3.0f, 0.0f, 0.0f });
    run(world, 1.0f);
    check(feet(right).x - feet(left).x >= 0.599f, "characters block each other", feet(right).x - feet(left).x);
    check(contacts == 1, "characters report one contact", static_cast<float>(contacts));
}

inline void testMovingBody()
{
    World world;
    addFloor(world);
    Body& lift = world.addStatic(Box{ { 2.0f, 0.5f, 2.0f } }, { 0.0f, 0.25f, 0.0f });
    MobileBody& player = addPlayer(world, { 0.0f, 0.5f, 0.0f });
    for (int i = 0; i < 60; ++i)
    {
        lift.setPosition(lift.position() + Vector3{ 0.0f, 0.03f, 0.0f });
        world.step(step);
    }
    checkNear(feet(player).y, 2.3f, 0.001f, "is carried by a lift");
    for (int i = 0; i < 60; ++i)
    {
        lift.setPosition(lift.position() - Vector3{ 0.0f, 0.03f, 0.0f });
        world.step(step);
        check(player.isGrounded(), "stays on a lift going down");
    }
}
