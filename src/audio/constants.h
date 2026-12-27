#pragma once

namespace ethyn
{
    // Streams survive frames this long, in audio frames: about 500 ms with both raylib buffers.
    inline constexpr int streamBufferSize = 12000;
}
