#pragma once

#include <string>

#include <raylib.h>

#include <ethyn/audio/play_options.h>

namespace ethyn
{
    // Owns the raylib resources of a single playback, released as soon as it finishes.
    class Voice
    {
    public:
        Voice(const ::Sound& samples, const PlayOptions& options);
        Voice(const std::string& path, const PlayOptions& options);
        ~Voice();

        Voice(const Voice&) = delete;
        Voice& operator=(const Voice&) = delete;

        void update();

        void pause();
        void resume();
        void stop();

        bool isPaused() const { return paused_; }
        bool isFinished() const { return finished_; }

        void setVolume(float volume);
        void setPitch(float pitch);
        void setPan(float pan);

    private:
        void start();
        void applyVolume() const;
        bool isStreamed() const { return music_.ctxData != nullptr; }

        PlayOptions options_;
        ::Sound     alias_{};
        ::Music     music_{};
        AudioStream stream_{};   // The one of alias_ or music_
        bool        paused_   = false;
        bool        finished_ = false;
    };
}
