#include <cstdio>

#include "physics/checks.h"
#include "physics/contact_tests.h"
#include "physics/crate_tests.h"
#include "physics/falling_tests.h"
#include "physics/obstacle_tests.h"
#include "physics/platform_tests.h"
#include "physics/raycast_tests.h"
#include "physics/rotation_tests.h"
#include "physics/vector_tests.h"
#include "physics/walking_tests.h"

int main()
{
    testVectors();
    testRotation();

    testFallAndRest();
    testFastFall();
    testJump();
    testCeiling();

    testWalk();
    testSeams();
    testSlopes();
    testSteepSlide();
    testStairs();
    testLedge();

    testWalls();
    testGroove();
    testRoundObstacles();
    testCharactersCollide();
    testMovingBody();

    testCrateFalls();
    testCratesStack();
    testCrateIsPushed();
    testCrateAgainstWall();
    testCrateOverSeams();
    testCrateLeavesLedge();
    testStandOnCrate();
    testRoundBodies();
    testTurnedCrate();
    testPush();

    testPlatformCarries();
    testWalkOnPlatform();
    testTurningPlatform();
    testJumpFromPlatform();
    testPlatformPushes();
    testTeleportedPlatform();
    testRemoveSupport();

    testTriggers();
    testContactsAreStable();
    testRemoveDuringContact();

    testRaycast();

    if (failures == 0) std::puts("All physics checks passed");
    return failures == 0 ? 0 : 1;
}
