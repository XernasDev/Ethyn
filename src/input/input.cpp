#include <ethyn/input/input.h>

#include <bitset>
#include <cstddef>

#include <raylib.h>

#include "input/fixed_step_input.h"

namespace ethyn
{
    namespace
    {
        constexpr std::size_t keyCount = static_cast<std::size_t>(Key::RightAlt) + 1;

        std::bitset<keyCount> pendingPresses;
        std::bitset<keyCount> pendingReleases;
        bool insideFixedStep = false;

        // Key values match raylib's, which numbers mouse buttons separately from the keyboard.
        static_assert(static_cast<int>(Key::MouseMiddle) == MOUSE_BUTTON_MIDDLE);
        static_assert(static_cast<int>(Key::Num9) == KEY_NINE);
        static_assert(static_cast<int>(Key::Z) == KEY_Z);
        static_assert(static_cast<int>(Key::ArrowUp) == KEY_UP);
        static_assert(static_cast<int>(Key::F12) == KEY_F12);
        static_assert(static_cast<int>(Key::RightAlt) == KEY_RIGHT_ALT);

        bool isMouseButton(int code) { return code <= MOUSE_BUTTON_MIDDLE; }

        bool pressedThisFrame(int code)
        {
            return isMouseButton(code) ? IsMouseButtonPressed(code) : IsKeyPressed(code);
        }

        bool releasedThisFrame(int code)
        {
            return isMouseButton(code) ? IsMouseButtonReleased(code) : IsKeyReleased(code);
        }
    }

    Vector2 Input::mousePosition()
    {
        const ::Vector2 position = GetMousePosition();
        return { position.x, position.y };
    }

    bool Input::isPressing(Key key)
    {
        const int code = static_cast<int>(key);
        return isMouseButton(code) ? IsMouseButtonDown(code) : IsKeyDown(code);
    }

    bool Input::hasPressed(Key key)
    {
        const int code = static_cast<int>(key);
        return insideFixedStep ? pendingPresses[code] : pressedThisFrame(code);
    }

    bool Input::hasReleased(Key key)
    {
        const int code = static_cast<int>(key);
        return insideFixedStep ? pendingReleases[code] : releasedThisFrame(code);
    }

    void fixed_step_input::capture()
    {
        for (std::size_t i = 0; i < keyCount; ++i)
        {
            const int code = static_cast<int>(i);
            if (pressedThisFrame(code)) pendingPresses.set(i);
            if (releasedThisFrame(code)) pendingReleases.set(i);
        }
    }

    void fixed_step_input::beginStep()
    {
        insideFixedStep = true;
    }

    void fixed_step_input::endStep()
    {
        insideFixedStep = false;
        pendingPresses.reset();
        pendingReleases.reset();
    }
}
