#pragma once

// What raylib is allowed to write to the console: warnings and errors by default, not every resource it loads.
namespace ethyn::logging
{
    void setDebug(bool debug);
    void apply();   // Before the first raylib call that writes: opening the window or the audio device
}
