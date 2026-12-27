#pragma once

namespace ethyn::physics
{
    inline constexpr float contactTolerance = 1e-4f;
    inline constexpr float slidingTolerance = 1e-4f;   // Relative to the length of the motion
    inline constexpr float touchDistance    = 0.002f;
    inline constexpr float snapMargin       = 0.01f;

    inline constexpr int maxSlideIterations = 5;
    inline constexpr int maxPushIterations  = 4;
    inline constexpr int maxCastIterations  = 64;
}
