#pragma once

#include <ethyn/core/window.h>

namespace ethyn
{
    class Engine
    {
    public:
        explicit Engine(Window& window);

        void setTargetFps(int fps) { targetFps_ = fps; }
        void setFixedStep(float seconds);
        void setShowFps(bool show) { showFps_ = show; }

        int run() const;

        static void stop();   // Ends run() once the current frame is over, callable from anywhere

    private:
        Window& window_;
        int     targetFps_ = 60;
        float   fixedStep_ = 1.0f / 60.0f;
        bool    showFps_   = false;
    };
}
