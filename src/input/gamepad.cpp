#include <ethyn/input/input.h>

#include <algorithm>
#include <ranges>
#include <utility>

#include <raylib.h>

#include "input/constants.h"
#include "input/input_events.h"

namespace ethyn
{
    namespace
    {
        // The numbers a public function has to look at: all of them, one, or none when it does not exist.
        auto selected(int gamepad)
        {
            if (gamepad == Input::anyGamepad) return std::views::iota(0, gamepadCount);

            const bool exists = gamepad >= 0 && gamepad < gamepadCount;
            return std::views::iota(gamepad, exists ? gamepad + 1 : gamepad);
        }

        Vector2 withoutDeadZone(Vector2 stick)
        {
            const float tilt = length(stick);
            if (tilt <= stickDeadZone) return {};

            const float corrected = std::min((tilt - stickDeadZone) / (1.0f - stickDeadZone), 1.0f);
            return normalized(stick) * corrected;
        }

        Vector2 mostTiltedStick(int gamepad, GamepadAxis xAxis, GamepadAxis yAxis)
        {
            Vector2 mostTilted;
            for (const int i : selected(gamepad))
            {
                const Vector2 stick { GetGamepadAxisMovement(i, xAxis), GetGamepadAxisMovement(i, yAxis) };
                if (length(stick) > length(mostTilted)) mostTilted = stick;
            }
            return withoutDeadZone(mostTilted);
        }

        float mostPressedTrigger(int gamepad, GamepadAxis axis)
        {
            float mostPressed = -1.0f;   // Released, for raylib
            for (const int i : selected(gamepad))
                mostPressed = std::max(mostPressed, GetGamepadAxisMovement(i, axis));
            return (mostPressed + 1.0f) * 0.5f;
        }
    }

    bool Input::hasGamepad(int gamepad)
    {
        return std::ranges::any_of(selected(gamepad), [](int i) { return IsGamepadAvailable(i); });
    }

    bool Input::isPressing(GamepadButton button, int gamepad)
    {
        const int code = std::to_underlying(button);
        return std::ranges::any_of(selected(gamepad), [code](int i) { return IsGamepadButtonDown(i, code); });
    }

    bool Input::hasPressed(GamepadButton button, int gamepad)
    {
        const int code = std::to_underlying(button);
        const auto& pressed = InputEvents::current().pressedButtons;
        return std::ranges::any_of(selected(gamepad), [&](int i) { return pressed[i][code]; });
    }

    bool Input::hasReleased(GamepadButton button, int gamepad)
    {
        const int code = std::to_underlying(button);
        const auto& released = InputEvents::current().releasedButtons;
        return std::ranges::any_of(selected(gamepad), [&](int i) { return released[i][code]; });
    }

    Vector2 Input::leftStick(int gamepad) { return mostTiltedStick(gamepad, GAMEPAD_AXIS_LEFT_X, GAMEPAD_AXIS_LEFT_Y); }
    Vector2 Input::rightStick(int gamepad) { return mostTiltedStick(gamepad, GAMEPAD_AXIS_RIGHT_X, GAMEPAD_AXIS_RIGHT_Y); }

    float Input::leftTrigger(int gamepad) { return mostPressedTrigger(gamepad, GAMEPAD_AXIS_LEFT_TRIGGER); }
    float Input::rightTrigger(int gamepad) { return mostPressedTrigger(gamepad, GAMEPAD_AXIS_RIGHT_TRIGGER); }
}
