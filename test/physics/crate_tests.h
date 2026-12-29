#pragma once

#include <cmath>
#include <vector>

#include "physics/checks.h"

inline MobileBody& addCrate(World& world, Vector3 position, float mass = 20.0f)
{
    return world.addMobile(Box{}, BodySettings{ .mass = mass }, position);
}

inline void testCrateFalls()
{
    World world;
    addFloor(world);
    MobileBody& crate = addCrate(world, { 0.0f, 5.0f, 0.0f });
    run(world, 3.0f);
    checkNear(crate.position().y, 0.5f, 0.001f, "a crate rests on the floor");
    check(crate.isGrounded(), "a resting crate is grounded");

    const Vector3 rest = crate.position();
    run(world, 10.0f);
    checkNear(ethyn::length(crate.position() - rest), 0.0f, 0.001f, "a crate does not drift at rest");
}

inline void testCratesStack()
{
    World world;
    addFloor(world);
    std::vector<MobileBody*> crates;
    for (int i = 5; i >= 0; --i)
        crates.push_back(&addCrate(world, { 0.1f * static_cast<float>(i % 2), 1.0f + 1.5f * static_cast<float>(i), 0.0f }));
    run(world, 10.0f);
    for (int i = 0; i < 6; ++i)
        checkNear(crates[5 - i]->position().y, 0.5f + static_cast<float>(i), 0.005f, "crates stack");

    MobileBody& bottom = *crates[5];
    bottom.setVelocity({ 0.0f, 0.0f, 3.0f });
    run(world, 2.0f);
    checkNear(crates[0]->position().z, bottom.position().z, 0.02f, "a crate takes along the ones above");
}

inline void testCrateIsPushed()
{
    float previousDistance = 5.0f;
    for (const float mass : { 5.0f, 20.0f, 70.0f, 500.0f })
    {
        World world;
        addFloor(world);
        MobileBody& player = addPlayer(world);
        MobileBody& crate = addCrate(world, { 1.0f, 0.5f, 0.0f }, mass);
        run(world, 0.1f);
        player.walk({ 5.0f, 0.0f, 0.0f });
        run(world, 1.0f);

        const float distance = crate.position().x - 1.0f;
        check(distance > 0.05f && distance < previousDistance, "a heavier crate is slower to push", distance);
        check(crate.position().x - player.position().x >= 0.798f, "the player never enters a crate", crate.position().x - player.position().x);
        checkNear(crate.position().y, 0.5f, 0.001f, "a pushed crate stays on the floor");
        previousDistance = distance;

        player.walk({});
        run(world, 1.0f);
        const Vector3 stop = crate.position();
        run(world, 1.0f);
        checkNear(ethyn::length(crate.position() - stop), 0.0f, 0.001f, "a crate stops when nobody pushes it");
    }
}

inline void testCrateAgainstWall()
{
    World world;
    addFloor(world);
    world.addStatic(Box{ { 1.0f, 4.0f, 10.0f } }, { 4.0f, 2.0f, 0.0f });
    MobileBody& player = addPlayer(world);
    MobileBody& first = addCrate(world, { 1.0f, 0.5f, 0.0f });
    MobileBody& second = addCrate(world, { 2.1f, 0.5f, 0.0f });
    run(world, 0.1f);
    player.walk({ 5.0f, 0.0f, 0.0f });
    run(world, 3.0f);
    checkNear(second.position().x, 3.0f, 0.002f, "a crate stops against a wall");
    checkNear(first.position().x, 2.0f, 0.004f, "a crate stops against another one");
    checkNear(feet(player).x, 1.2f, 0.006f, "the player stops with them");
}

inline void testCrateOverSeams()
{
    World world;
    for (int i = 0; i < 80; ++i)
        world.addStatic(Box{ { 0.25f, 1.0f, 5.0f } }, { 0.25f * static_cast<float>(i), -0.5f, 0.0f });
    MobileBody& crate = world.addMobile(Box{}, BodySettings{ .mass = 20.0f, .friction = 0.0f }, { 1.0f, 0.5f, 0.0f });
    run(world, 0.1f);
    crate.setVelocity({ 4.0f, 0.0f, 0.0f });
    run(world, 3.0f);
    checkNear(crate.position().x, 13.0f, 0.02f, "a crate slides over floor seams, forever on ice");
    checkNear(crate.position().y, 0.5f, 0.001f, "a crate does not bounce on floor seams");
}

inline void testCrateLeavesLedge()
{
    World world;
    addFloor(world);
    world.addStatic(Box{ { 4.0f, 2.0f, 4.0f } }, { 0.0f, 1.0f, 0.0f });
    MobileBody& crate = addCrate(world, { 1.0f, 2.5f, 0.0f });
    MobileBody& player = addPlayer(world, { 0.0f, 2.0f, 0.0f });
    run(world, 0.1f);
    player.walk({ 3.0f, 0.0f, 0.0f });
    run(world, 0.9f);
    player.walk({});
    run(world, 2.0f);
    checkNear(crate.position().y, 0.5f, 0.001f, "a crate pushed off a ledge falls");
}

inline void testStandOnCrate()
{
    World world;
    addFloor(world);
    MobileBody& crate = addCrate(world, { 0.0f, 0.5f, 0.0f });
    MobileBody& player = addPlayer(world, { 0.0f, 2.0f, 0.0f });
    run(world, 2.0f);
    checkNear(feet(player).y, 1.0f, 0.001f, "the player stands on a crate");
    checkNear(crate.position().y, 0.5f, 0.001f, "the crate holds");
    player.jump(1.0f);
    run(world, 0.2f);
    check(!player.isGrounded(), "the player jumps from a crate");
}

inline void testRoundBodies()
{
    World world;
    addFloor(world);
    world.addStatic(Sphere{ 1.0f }, { 5.0f, 0.5f, 0.0f });
    MobileBody& ball = world.addMobile(Sphere{ 0.5f }, BodySettings{ .mass = 5.0f }, { 0.0f, 3.0f, 0.0f });
    MobileBody& crate = addCrate(world, { 0.0f, 0.5f, 5.0f });
    world.addStatic(Capsule{ 4.0f, 0.5f }, { 3.0f, 2.0f, 5.0f });
    run(world, 2.0f);
    checkNear(ball.position().y, 0.5f, 0.001f, "a ball rests on the floor");
    crate.walk({ 2.0f, 0.0f, 0.0f });
    run(world, 2.0f);
    checkNear(crate.position().x, 2.0f, 0.002f, "a crate stops against a capsule");
}

inline void testTurnedCrate()
{
    World world;
    addFloor(world);
    world.addStatic(Box{ { 1.0f, 4.0f, 10.0f } }, { 4.0f, 2.0f, 0.0f });
    MobileBody& crate = addCrate(world, { 0.0f, 0.5f, 0.0f });
    crate.setTransform({ crate.position(), Quaternion::fromEuler(0.0f, 45.0f, 0.0f), { 1.0f, 1.0f, 1.0f } });
    crate.walk({ 3.0f, 0.0f, 0.0f });
    run(world, 2.0f);
    checkNear(crate.position().x, 3.5f - std::sqrt(0.5f), 0.002f, "the corner of a turned crate stops against a wall");
}

inline void testPush()
{
    World world;
    addFloor(world);
    MobileBody& light = addCrate(world, { 0.0f, 0.5f, 0.0f }, 10.0f);
    MobileBody& heavy = addCrate(world, { 0.0f, 0.5f, 5.0f }, 20.0f);
    run(world, 0.1f);
    light.push({ 40.0f, 0.0f, 0.0f });
    heavy.push({ 40.0f, 0.0f, 0.0f });
    run(world, 2.0f);
    checkNear(light.position().x, 4.0f * 4.0f / (2.0f * 9.81f), 0.04f, "friction stops a pushed crate");
    checkNear(heavy.position().x, 2.0f * 2.0f / (2.0f * 9.81f), 0.02f, "a push has less effect on a heavier crate");

    light.push({ 0.0f, 50.0f, 0.0f });
    run(world, 0.2f);
    check(!light.isGrounded(), "a push upwards leaves the ground");
}
