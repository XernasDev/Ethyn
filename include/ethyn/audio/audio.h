#pragma once

namespace ethyn
{
    class Audio
    {
    public:
        Audio() = delete;

        static void setVolume(float volume);   // Applies on top of every sound and group
        static float volume();
    };
}
