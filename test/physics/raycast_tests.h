#pragma once

#include <cmath>

#include "physics/checks.h"

inline void testRaycast()
{
    World world;
    addFloor(world);
    Body& box = world.addStatic(Box{ { 1.0f, 1.0f, 1.0f } }, { 5.0f, 1.0f, 0.0f }, Quaternion::fromEuler(0.0f, 45.0f, 0.0f));
    Body& ball = world.addStatic(Sphere{ 1.0f }, { 0.0f, 1.0f, 10.0f });
    world.addTrigger(Box{}, { 2.0f, 1.0f, 0.0f });
    Character& player = world.addCharacter({}, {});

    const Vector3 eyes = player.position() + Vector3{ 0.0f, 1.0f, 0.0f };
    const auto boxHit = world.raycast(eyes, { 1.0f, 0.0f, 0.0f }, 100.0f);
    check(boxHit && boxHit->body == &box, "a ray ignores triggers and its own character");
    if (boxHit) checkNear(boxHit->distance, 5.0f - std::sqrt(0.5f), 0.001f, "ray distance to a rotated box");

    const auto ballHit = world.raycast(eyes, { 0.0f, 0.0f, 5.0f }, 100.0f);
    check(ballHit && ballHit->body == &ball, "a ray hits a sphere");
    if (ballHit) checkNear(ballHit->normal.z, -1.0f, 0.001f, "ray normal on a sphere");

    const auto floorHit = world.raycast({ 50.0f, 3.0f, 50.0f }, { 0.0f, -1.0f, 0.0f }, 100.0f);
    if (floorHit) checkNear(floorHit->normal.y, 1.0f, 0.001f, "ray normal on the floor");
    check(floorHit.has_value(), "a ray hits the floor");
    check(!world.raycast(eyes, { 0.0f, 1.0f, 0.0f }, 100.0f), "a ray can miss");
    check(!world.raycast(eyes, { 1.0f, 0.0f, 0.0f }, 2.0f), "a ray stops at its maximum distance");
    check(!world.raycast(eyes, {}, 10.0f), "a ray without direction hits nothing");
}
