#include <ethyn/core/engine.h>

#include <algorithm>
#include <stdexcept>

#include <raylib.h>

#include "audio/mixer.h"
#include "core/constants.h"
#include "core/fixed_step_time.h"
#include "core/logging.h"
#include "input/fixed_step_input.h"
#include "rendering/render_access.h"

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

        float pendingTime = 0.0f;
        while (!stopRequested && !window_.shouldClose())
        {
            RenderAccess::followWindow(window_.render());

            const float frameTime = GetFrameTime();
            pendingTime += std::min(frameTime, maxCatchUpTime);

            fixed_step_input::capture();
            while (pendingTime >= fixedStep_)
            {
                fixed_step_input::beginStep();
                RenderAccess::fixedUpdateAll(fixedStep_);
                fixed_step_input::endStep();
                pendingTime -= fixedStep_;
            }
            fixed_step_time::setFraction(pendingTime / fixedStep_);

            RenderAccess::updateAll(frameTime);
            Mixer::update();
            RenderAccess::drawAll();

            BeginDrawing();
            RenderAccess::drawOnWindow(window_.render());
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
