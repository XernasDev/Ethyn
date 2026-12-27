#pragma once

#include <optional>

#include <ethyn/audio/sound_group.h>

namespace ethyn
{
    struct PlayOptions
    {
        float volume = 1.0f;
        float pitch  = 1.0f;
        float pan    = 0.0f;   // -1 is left, 1 is right
        bool  loop   = false;
        std::optional<SoundGroup> group = std::nullopt;
    };
}
