#include <ethyn/core/engine.h>

#include <algorithm>
#include <stdexcept>

#include <raylib.h>

#include "audio/mixer.h"
#include "core/constants.h"
#include "core/fixed_step_time.h"
#include "core/logging.h"
#include "input/fixed_step_input.h"

namespace ethyn
{
    namespace
    {
        bool stopRequested = false;
    }

    Engine::Engine(Window& window)
        : window_(window)
    {
    }

    void Engine::setFixedStep(float seconds)
    {
        if (seconds <= 0.0f)
            throw std::invalid_argument("ethyn::Engine: the fixed step must be positive");

        fixedStep_ = seconds;
    }

    int Engine::run() const
    {
        SetTargetFPS(targetFps_);
        Surface& surface = window_.surface();
        int width = window_.width();
        int height = window_.height();
        surface.resize(width, height);

        float pendingTime = 0.0f;
        while (!stopRequested && !window_.shouldClose())
        {
            // IsWindowResized can miss Window::setFullscreen, which resizes in the middle of a frame.
            if (window_.width() != width || window_.height() != height)
            {
                width = window_.width();
                height = window_.height();
                surface.resize(width, height);
            }

            const float frameTime = GetFrameTime();
            pendingTime += std::min(frameTime, maxCatchUpTime);

            fixed_step_input::capture();
            while (pendingTime >= fixedStep_)
            {
                fixed_step_input::beginStep();
                surface.fixedUpdate(fixedStep_);
                fixed_step_input::endStep();
                pendingTime -= fixedStep_;
            }
            fixed_step_time::setFraction(pendingTime / fixedStep_);

            surface.update(frameTime);
            Mixer::update();
            surface.render();

            BeginDrawing();
            surface.draw();
            if (showFps_) DrawFPS(10, 10);
            EndDrawing();
        }
        stopRequested = false;
        return 0;
    }

    void Engine::stop()
    {
        stopRequested = true;
    }

    void Engine::setDebug(bool debug)
    {
        logging::setDebug(debug);
    }
}
