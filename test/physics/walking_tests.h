#pragma once

#include <cmath>

#include "physics/checks.h"

inline void testWalk()
{
    World world;
    addFloor(world);
    Character& player = world.addCharacter({}, {});
    run(world, 0.1f);
    player.walk({ 5.0f, 0.0f, 0.0f });
    run(world, 1.0f);
    checkNear(player.position().x, 5.0f, 0.01f, "walks at the asked speed");
    checkNear(player.velocity().x, 5.0f, 0.01f, "reports its velocity");
}

inline void testSeams()
{
    World world;
    for (int i = 0; i < 40; ++i)
        world.addStatic(Box{ { 0.25f, 1.0f, 5.0f } }, { 0.25f * static_cast<float>(i), -0.5f, 0.0f });
    Character& player = world.addCharacter({}, {});
    run(world, 0.1f);
    player.walk({ 4.0f, 0.0f, 0.0f });
    float highest = 0.0f;
    for (int i = 0; i < 120; ++i)
    {
        world.step(step);
        highest = std::fmax(highest, std::fabs(player.position().y));
        check(player.isGrounded(), "stays grounded over floor seams");
    }
    checkNear(player.position().x, 8.0f, 0.02f, "is not slowed down by floor seams");
    checkNear(highest, 0.0f, 0.001f, "does not bounce on floor seams");
}

inline void testSlopes()
{
    for (const float degrees : { 10.0f, 30.0f, 44.0f, 46.0f, 60.0f, 80.0f })
    {
        World world;
        addFloor(world);
        addRamp(world, degrees);
        Character& player = world.addCharacter({}, {});
        run(world, 0.1f);
        player.walk({ 4.0f, 0.0f, 0.0f });
        run(world, 3.0f);
        if (degrees < 45.0f)
        {
            check(player.position().y > 5.0f * std::sin(ethyn::radians(degrees)), "climbs a slope under the limit", player.position().y);
            check(player.isGrounded(), "grounded on a slope");

            player.walk({});
            const Vector3 stop = player.position();
            run(world, 2.0f);
            checkNear(ethyn::length(player.position() - stop), 0.0f, 0.001f, "does not slide down a walkable slope");

            player.walk({ -6.0f, 0.0f, 0.0f });
            bool alwaysGrounded = true;
            for (int i = 0; i < 30; ++i) { world.step(step); alwaysGrounded &= player.isGrounded(); }
            check(alwaysGrounded, "stays on the ground when walking down");
        }
        else
            checkNear(player.position().y, 0.0f, 0.05f, "does not climb a slope over the limit");
    }
}

inline void testSteepSlide()
{
    World world;
    addFloor(world);
    addRamp(world, 60.0f);
    Character& player = world.addCharacter({}, { 4.0f, 6.0f, 0.0f });
    run(world, 0.5f);
    check(!player.isGrounded(), "not grounded on a steep slope");
    player.walk({ 4.0f, 0.0f, 0.0f });
    run(world, 3.0f);
    checkNear(player.position().y, 0.0f, 0.05f, "slides down a steep slope, even pushing against it");
    check(player.isGrounded(), "lands at the bottom of a steep slope");
}

inline void testStairs()
{
    for (const float height : { 0.05f, 0.1f, 0.2f, 0.29f, 0.3f, 0.33f, 0.4f, 0.6f })
    {
        World world;
        addFloor(world);
        addStairs(world, height, 8);
        Character& player = world.addCharacter({}, {});
        run(world, 0.1f);
        player.walk({ 2.0f, 0.0f, 0.0f });
        run(world, 2.5f);
        if (height <= 0.3f)
        {
            checkNear(player.position().x, 5.0f, 0.1f, "is not slowed down by stairs");
            check(player.position().y >= height * 6.0f - 0.001f, "climbs steps up to the limit", player.position().y);
            player.walk({ -2.0f, 0.0f, 0.0f });
            bool alwaysGrounded = true;
            for (int i = 0; i < 150; ++i) { world.step(step); alwaysGrounded &= player.isGrounded(); }
            check(alwaysGrounded, "walks down the stairs without falling");
            checkNear(player.position().y, 0.0f, 0.001f, "comes back to the floor");
        }
        else
            checkNear(player.position().y, 0.0f, 0.001f, "does not climb steps over the limit");
    }
}

inline void testLedge()
{
    World world;
    addFloor(world);
    world.addStatic(Box{ { 4.0f, 2.0f, 4.0f } }, { 0.0f, 1.0f, 0.0f });
    Character& player = world.addCharacter({}, { 0.0f, 2.0f, 0.0f });
    run(world, 0.1f);
    player.walk({ 2.0f, 0.0f, 0.0f });
    run(world, 1.05f);
    checkNear(player.position().y, 2.0f, 0.001f, "keeps its feet flat on a ledge");
    run(world, 2.0f);
    checkNear(player.position().y, 0.0f, 0.001f, "falls off a ledge");

    CharacterSettings settings;
    settings.jumpHeight = 1.8f;
    Character& jumper = world.addCharacter(settings, { -2.5f, 0.0f, 0.0f });
    run(world, 0.1f);
    jumper.walk({ 2.0f, 0.0f, 0.0f });
    jumper.jump();
    run(world, 2.0f);
    checkNear(jumper.position().y, 0.0f, 0.001f, "cannot jump on a ledge higher than its jump");
}
