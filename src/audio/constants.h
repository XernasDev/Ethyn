#pragma once

namespace ethyn
{
    // Streams survive frames this long, in audio frames: about 500 ms with both raylib buffers.
    inline constexpr int streamBufferSize = 12000;

    // Closer sounds get centered little by little, so that they do not jump from one side to the other.
    inline constexpr float closestDistance = 1.0f;
}
