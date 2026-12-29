#pragma once

namespace ethyn
{
    class SoundSource;

    // What the place of a source changes to its sounds, on top of their own volume and pan.
    struct Placement
    {
        float volume = 1.0f;
        float pan    = 0.0f;
    };

    Placement placementOf(const SoundSource& source);
}
