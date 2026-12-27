#include <ethyn/audio/audio.h>

namespace ethyn
{
    namespace
    {
        float masterVolume = 1.0f;
    }

    void Audio::setVolume(float volume) { masterVolume = volume; }
    float Audio::volume() { return masterVolume; }
}
