#pragma once

#include <memory>
#include <vector>

#include <ethyn/audio/play_options.h>
#include <ethyn/audio/playback.h>
#include <ethyn/ecs/module.h>

namespace ethyn
{
    class Sound;

    // Plays sounds from the position of its actor, heard by the active camera of the same layer.
    // Once its actor is removed, looping sounds stop and the others finish where they were.
    class SoundSource : public Module
    {
    public:
        explicit SoundSource(float range = 30.0f) : range(range) {}

        Playback play(const Sound& sound, const PlayOptions& options = {});

        void onUpdate(float) override;
        void onStop() override;

        float range;   // Distance from which nothing is heard, the volume decreases until there

    private:
        std::vector<std::shared_ptr<Voice>> voices_;
    };
}
