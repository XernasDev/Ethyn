#include <ethyn/audio/playback.h>

#include <utility>

#include "audio/voice.h"

namespace ethyn
{
    Playback::Playback(std::shared_ptr<Voice> voice)
        : voice_(std::move(voice))
    {
    }

    void Playback::pause() { if (voice_) voice_->pause(); }
    void Playback::resume() { if (voice_) voice_->resume(); }
    void Playback::stop() { if (voice_) voice_->stop(); }

    bool Playback::isPaused() const { return voice_ && voice_->isPaused(); }
    bool Playback::isFinished() const { return !voice_ || voice_->isFinished(); }

    void Playback::setVolume(float volume) { if (voice_) voice_->setVolume(volume); }
    void Playback::setPitch(float pitch) { if (voice_) voice_->setPitch(pitch); }
    void Playback::setPan(float pan) { if (voice_) voice_->setPan(pan); }
}
