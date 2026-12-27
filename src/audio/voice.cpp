#include "audio/voice.h"

#include <stdexcept>

#include <ethyn/audio/audio.h>

namespace ethyn
{
    Voice::Voice(const ::Sound& samples, const PlayOptions& options)
        : options_(options), alias_(LoadSoundAlias(samples)), stream_(alias_.stream)
    {
        start();
    }

    Voice::Voice(const std::string& path, const PlayOptions& options)
        : options_(options), music_(LoadMusicStream(path.c_str())), stream_(music_.stream)
    {
        if (music_.frameCount == 0)
        {
            UnloadMusicStream(music_);
            throw std::runtime_error("ethyn::Sound: failed to stream '" + path + "'");
        }

        music_.looping = options.loop;
        start();
    }

    Voice::~Voice()
    {
        stop();
    }

    void Voice::start()
    {
        applyVolume();
        setPitch(options_.pitch);
        setPan(options_.pan);
        PlayAudioStream(stream_);
        if (isStreamed()) UpdateMusicStream(music_);
    }

    void Voice::update()
    {
        if (finished_ || paused_) return;

        if (isStreamed()) UpdateMusicStream(music_);

        if (IsAudioStreamPlaying(stream_))
            applyVolume();
        else
            stop();
    }

    void Voice::pause()
    {
        if (finished_) return;

        PauseAudioStream(stream_);
        paused_ = true;
    }

    void Voice::resume()
    {
        if (finished_) return;

        ResumeAudioStream(stream_);
        paused_ = false;
    }

    void Voice::stop()
    {
        if (finished_) return;

        StopAudioStream(stream_);
        if (isStreamed())
            UnloadMusicStream(music_);
        else
            UnloadSoundAlias(alias_);

        paused_   = false;
        finished_ = true;
    }

    void Voice::setVolume(float volume)
    {
        options_.volume = volume;
        if (!finished_) applyVolume();
    }

    void Voice::setPitch(float pitch)
    {
        if (!finished_) SetAudioStreamPitch(stream_, pitch);
    }

    void Voice::setPan(float pan)
    {
        if (!finished_) SetAudioStreamPan(stream_, pan);
    }

    void Voice::applyVolume() const
    {
        const float groupVolume = options_.group ? options_.group->volume() : 1.0f;
        SetAudioStreamVolume(stream_, options_.volume * groupVolume * Audio::volume());
    }
}
