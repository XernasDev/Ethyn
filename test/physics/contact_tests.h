#pragma once

#include "physics/checks.h"

inline void testTriggers()
{
    World world;
    addFloor(world);
    Body& zone = world.addTrigger(Box{ { 1.0f, 2.0f, 4.0f } }, { 3.0f, 1.0f, 0.0f });
    Body& wire = world.addTrigger(Box{ { 0.01f, 2.0f, 4.0f } }, { 6.0f, 1.0f, 0.0f });
    int entered = 0, left = 0, wireCrossed = 0;
    zone.onContact  = [&](Body&) { ++entered; };
    zone.onSeparate = [&](Body&) { ++left; };
    wire.onContact  = [&](Body&) { ++wireCrossed; };

    Character& player = world.addCharacter({}, {});
    run(world, 0.1f);
    player.walk({ 3.0f, 0.0f, 0.0f });
    run(world, 1.0f);
    check(entered == 1 && left == 0, "enters a trigger once", static_cast<float>(entered));
    checkNear(player.position().x, 3.0f, 0.01f, "is not blocked by a trigger");
    player.walk({ 90.0f, 0.0f, 0.0f });
    run(world, 0.2f);
    check(entered == 1 && left == 1, "leaves a trigger once", static_cast<float>(left));
    check(wireCrossed == 1, "a thin trigger is never missed", static_cast<float>(wireCrossed));
}

inline void testContactsAreStable()
{
    World world;
    addFloor(world);
    world.addStatic(Box{ { 4.0f, 0.3f, 4.0f } }, { 4.0f, 0.15f, 0.0f });
    Character& player = world.addCharacter({}, {});
    int started = 0, ended = 0;
    player.onContact  = [&](Body&) { ++started; };
    player.onSeparate = [&](Body&) { ++ended; };
    run(world, 1.0f);
    check(started == 1 && ended == 0, "resting contact is reported once", static_cast<float>(started));
    player.walk({ 2.0f, 0.0f, 0.0f });
    run(world, 1.5f);
    check(started == 2 && ended == 1, "contacts change once when stepping up", static_cast<float>(started * 10 + ended));
}

inline void testRemoveDuringContact()
{
    World world;
    addFloor(world);
    Body& coin = world.addTrigger(Sphere{ 0.3f }, { 1.0f, 0.5f, 0.0f });
    Character& player = world.addCharacter({}, {});
    int collected = 0;
    coin.onContact = [&](Body&) { ++collected; world.remove(coin); };
    player.walk({ 2.0f, 0.0f, 0.0f });
    run(world, 2.0f);
    check(collected == 1, "a body can remove itself from its own callback", static_cast<float>(collected));

    world.remove(player);
    run(world, 0.1f);
}
