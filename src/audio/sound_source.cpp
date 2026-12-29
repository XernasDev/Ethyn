#include <ethyn/audio/sound_source.h>

#include <ethyn/audio/sound.h>

#include "audio/placement.h"
#include "audio/voice.h"

namespace ethyn
{
    Playback SoundSource::play(const Sound& sound, const PlayOptions& options)
    {
        const Playback playback = sound.play(options, placementOf(*this));
        if (playback.voice_) voices_.push_back(playback.voice_);
        return playback;
    }

    void SoundSource::onUpdate(float)
    {
        std::erase_if(voices_, [](const std::shared_ptr<Voice>& voice) { return voice->isFinished(); });
        if (voices_.empty()) return;

        const Placement placement = placementOf(*this);
        for (const std::shared_ptr<Voice>& voice : voices_)
            voice->setPlacement(placement);
    }

    void SoundSource::onStop()
    {
        for (const std::shared_ptr<Voice>& voice : voices_)
            if (voice->isLooping()) voice->stop();
        voices_.clear();
    }
}
