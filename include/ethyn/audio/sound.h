#pragma once

#include <expected>
#include <memory>
#include <string>

#include <ethyn/audio/play_options.h>
#include <ethyn/audio/playback.h>
#include <ethyn/core/error.h>

namespace ethyn
{
    struct Placement;

    enum class SoundStorage
    {
        Loaded,    // Kept in memory: plays instantly, best for short sounds
        Streamed   // Read from the file while playing, best for long sounds
    };

    // Lightweight handle: copies share the same sound, stopped and freed along with the last of them.
    class Sound
    {
    public:
        Sound() = default;

        static std::expected<Sound, Error> load(const std::string& path, SoundStorage storage = SoundStorage::Loaded);

        bool isLoaded() const { return data_ != nullptr; }

        Playback play(const PlayOptions& options = {}) const;   // Overlaps with the previous plays
        void stop() const;

    private:
        friend class SoundSource;

        struct Data;

        Playback play(const PlayOptions& options, const Placement& placement) const;

        std::shared_ptr<const Data> data_;
    };
}
