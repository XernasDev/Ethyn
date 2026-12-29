#pragma once

#include <string>

#include <raylib.h>

#include <ethyn/audio/play_options.h>

#include "audio/placement.h"

namespace ethyn
{
    // Owns the raylib resources of a single playback, released as soon as it finishes.
    class Voice
    {
    public:
        Voice(const ::Sound& samples, const PlayOptions& options, const Placement& placement);
        Voice(const std::string& path, const PlayOptions& options, const Placement& placement);
        ~Voice();

        Voice(const Voice&) = delete;
        Voice& operator=(const Voice&) = delete;

        void update();

        void pause();
        void resume();
        void stop();

        bool isPaused() const { return paused_; }
        bool isFinished() const { return finished_; }
        bool isLooping() const { return options_.loop; }

        void setVolume(float volume);
        void setPitch(float pitch);
        void setPan(float pan);
        void setPlacement(const Placement& placement);

    private:
        void start();
        void applyVolume() const;
        void applyPan() const;
        bool isStreamed() const { return music_.ctxData != nullptr; }

        PlayOptions options_;
        Placement   placement_;
        ::Sound     alias_{};
        ::Music     music_{};
        AudioStream stream_{};   // The one of alias_ or music_
        bool        paused_   = false;
        bool        finished_ = false;
    };
}
