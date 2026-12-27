#include "audio/mixer.h"

#include <raylib.h>

#include "audio/constants.h"
#include "audio/voice.h"
#include "core/logging.h"

namespace ethyn
{
    namespace
    {
        std::shared_ptr<Mixer> mixer;
    }

    Mixer::Mixer()
    {
        logging::apply();
        InitAudioDevice();
        SetAudioStreamBufferSizeDefault(streamBufferSize);
    }

    Mixer::~Mixer()
    {
        if (hasDevice()) CloseAudioDevice();
    }

    std::shared_ptr<Mixer> Mixer::open()
    {
        if (!mixer) mixer.reset(new Mixer());
        return mixer;
    }

    void Mixer::update()
    {
        if (!mixer) return;

        std::erase_if(mixer->voices_, [](const std::weak_ptr<Voice>& observed)
        {
            const std::shared_ptr<Voice> voice = observed.lock();
            if (voice) voice->update();
            return !voice || voice->isFinished();
        });
    }

    bool Mixer::hasDevice() const { return IsAudioDeviceReady(); }

    void Mixer::add(const std::shared_ptr<Voice>& voice)
    {
        voices_.push_back(voice);
    }
}
