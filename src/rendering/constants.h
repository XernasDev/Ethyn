#pragma once

#include <cstddef>

namespace ethyn
{
    inline constexpr double nearDistance = 0.1;
    inline constexpr double farDistance  = 1000.0;

    inline constexpr std::size_t maxLights = 16;            // Size of the arrays in shaders/fragment/header.glsl
    inline constexpr std::size_t raylibMaterialMaps = 12;   // MAX_MATERIAL_MAPS, not exposed by raylib

    inline constexpr int samplesPerPixel = 4;   // For antialiasing, every OpenGL 3.3 driver supports it

    inline constexpr int circleSegments = 64;
    inline constexpr int cornerSegments = 16;
    inline constexpr int sphereSegments = 32;
    inline constexpr int maxPlaneSubdivisions = 255;   // Meshes number their vertices on 16 bits
    inline constexpr float longestMiter = 4.0f;        // Relative to the half thickness, for very sharp angles
}
