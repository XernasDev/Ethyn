#pragma once

#include <memory>

namespace ethyn
{
    class Voice;

    // One playing instance of a Sound. Ignoring it is fine: the sound plays until its end anyway.
    class Playback
    {
    public:
        Playback() = default;

        void pause();
        void resume();
        void stop();

        bool isPaused() const;
        bool isFinished() const;

        void setVolume(float volume);
        void setPitch(float pitch);
        void setPan(float pan);

    private:
        friend class Sound;
        friend class SoundSource;

        explicit Playback(std::shared_ptr<Voice> voice);

        std::shared_ptr<Voice> voice_;
    };
}
