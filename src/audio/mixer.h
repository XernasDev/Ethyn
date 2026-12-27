#pragma once

#include <memory>
#include <vector>

namespace ethyn
{
    class Voice;

    // Owns the audio device, opened with the first sound and closed after the last one.
    class Mixer
    {
    public:
        static std::shared_ptr<Mixer> open();
        static void update();

        ~Mixer();

        Mixer(const Mixer&) = delete;
        Mixer& operator=(const Mixer&) = delete;

        bool hasDevice() const;
        void add(const std::shared_ptr<Voice>& voice);

    private:
        Mixer();

        std::vector<std::weak_ptr<Voice>> voices_;
    };
}
