#include <ethyn/audio/sound.h>

#include <vector>

#include <raylib.h>

#include "audio/mixer.h"
#include "audio/placement.h"
#include "audio/voice.h"
#include "core/load_error.h"
#include "core/resource_cache.h"

namespace ethyn
{
    struct Sound::Data
    {
        Data(const std::string& path, SoundStorage storage)
            : path(path), storage(storage)
        {
        }

        ~Data()
        {
            stopVoices();
            UnloadSound(samples);
        }

        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        bool load()
        {
            return storage == SoundStorage::Loaded ? loadSamples() : checkStream();
        }

        bool loadSamples()
        {
            const Wave wave = LoadWave(path.c_str());
            if (wave.frameCount == 0) return false;

            if (mixer->hasDevice()) samples = LoadSoundFromWave(wave);
            UnloadWave(wave);

            return !mixer->hasDevice() || samples.frameCount > 0;
        }

        bool checkStream() const
        {
            if (!FileExists(path.c_str())) return false;
            if (!mixer->hasDevice()) return true;

            const ::Music music = LoadMusicStream(path.c_str());
            UnloadMusicStream(music);
            return music.frameCount > 0;
        }

        void stopVoices() const
        {
            for (const std::shared_ptr<Voice>& voice : voices)
                voice->stop();
            voices.clear();
        }

        std::shared_ptr<Mixer> mixer = Mixer::open();
        std::string  path;
        SoundStorage storage;
        ::Sound      samples{};
        mutable std::vector<std::shared_ptr<Voice>> voices;
    };

    std::expected<Sound, Error> Sound::load(const std::string& path, SoundStorage storage)
    {
        static ResourceCache<Data> loadedSounds;
        static ResourceCache<Data> streamedSounds;

        const auto data = (storage == SoundStorage::Loaded ? loadedSounds : streamedSounds).get(path, [&] -> Loaded<Data>
        {
            const auto loaded = std::make_shared<Data>(path, storage);
            if (!loaded->load())
                return loadError("ethyn::Sound: failed to load '" + path + "'");

            return loaded;
        });
        if (!data) return std::unexpected(data.error());

        Sound sound;
        sound.data_ = *data;
        return sound;
    }

    Playback Sound::play(const PlayOptions& options) const
    {
        return play(options, Placement{});
    }

    Playback Sound::play(const PlayOptions& options, const Placement& placement) const
    {
        if (!data_ || !data_->mixer->hasDevice()) return {};

        // raylib only loops streams without a gap.
        const bool streamed = data_->storage == SoundStorage::Streamed || options.loop;
        const auto voice = streamed ? std::make_shared<Voice>(data_->path, options, placement)
                                    : std::make_shared<Voice>(data_->samples, options, placement);

        std::erase_if(data_->voices, [](const std::shared_ptr<Voice>& v) { return v->isFinished(); });
        data_->voices.push_back(voice);
        data_->mixer->add(voice);
        return Playback(voice);
    }

    void Sound::stop() const
    {
        if (data_) data_->stopVoices();
    }
}
