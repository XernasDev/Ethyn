#pragma once

#include <cmath>

#include "physics/checks.h"

inline void testFallAndRest()
{
    World world;
    addFloor(world);
    Character& player = world.addCharacter({}, { 0.0f, 3.0f, 0.0f });
    run(world, 0.5f);
    checkNear(player.position().y, 3.0f - 0.5f * 9.81f * 0.25f, 0.01f, "free fall follows gravity");
    check(!player.isGrounded(), "not grounded while falling");
    run(world, 1.5f);
    checkNear(player.position().y, 0.0f, 0.001f, "rests on the floor");
    check(player.isGrounded(), "grounded at rest");

    const Vector3 rest = player.position();
    run(world, 10.0f);
    checkNear(ethyn::length(player.position() - rest), 0.0f, 0.001f, "does not drift at rest");
}

inline void testFastFall()
{
    World world;
    world.addStatic(Box{ { 10.0f, 0.02f, 10.0f } }, { 0.0f, -0.01f, 0.0f });
    Character& player = world.addCharacter({}, { 0.0f, 2.0f, 0.0f });
    player.launch({ 0.0f, -300.0f, 0.0f });
    run(world, 0.5f);
    checkNear(player.position().y, 0.0f, 0.001f, "never goes through a thin floor");
}

inline void testJump()
{
    for (const float height : { 0.5f, 1.2f, 3.0f })
    {
        World world;
        addFloor(world);
        CharacterSettings settings;
        settings.jumpHeight = height;
        Character& player = world.addCharacter(settings, {});
        run(world, 0.1f);
        player.jump();

        float top = 0.0f;
        for (int i = 0; i < 120; ++i)
        {
            world.step(step);
            if (i == 5) player.jump();   // In the air: ignored
            top = std::fmax(top, player.position().y);
        }
        checkNear(top, height, 0.01f, "jumps exactly as high as asked");
        check(player.isGrounded(), "lands after the jump");
    }
}

inline void testCeiling()
{
    World world;
    addFloor(world);
    world.addStatic(Box{ { 5.0f, 1.0f, 5.0f } }, { 0.0f, 2.5f, 0.0f });
    Character& player = world.addCharacter({}, {});
    run(world, 0.1f);
    player.jump();
    float top = 0.0f;
    for (int i = 0; i < 60; ++i) { world.step(step); top = std::fmax(top, player.position().y); }
    checkNear(top, 0.2f, 0.001f, "stops under a ceiling");
    check(player.isGrounded(), "falls back from a ceiling");
}
