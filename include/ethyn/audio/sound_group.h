#pragma once

#include <memory>

namespace ethyn
{
    // Volume shared by any set of sounds. Copies control the same group.
    class SoundGroup
    {
    public:
        void setVolume(float volume) { *volume_ = volume; }
        float volume() const { return *volume_; }

    private:
        std::shared_ptr<float> volume_ = std::make_shared<float>(1.0f);
    };
}
