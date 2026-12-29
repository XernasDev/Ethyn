#include <ethyn/input/input.h>

#include <bitset>
#include <cstddef>
#include <utility>

#include <raylib.h>

#include "input/fixed_step_input.h"

namespace ethyn
{
    namespace
    {
        constexpr std::size_t keyCount = std::to_underlying(Key::Menu) + 1;

        struct KeyChanges
        {
            std::bitset<keyCount> pressed;
            std::bitset<keyCount> released;
        };

        KeyChanges frameChanges;
        KeyChanges pendingChanges;   // Since the last fixed step
        bool insideFixedStep = false;

        // Key values match raylib's, which numbers mouse buttons separately from the keyboard.
        static_assert(std::to_underlying(Key::MouseForward) == MOUSE_BUTTON_EXTRA);
        static_assert(std::to_underlying(Key::Num9) == KEY_NINE);
        static_assert(std::to_underlying(Key::Z) == KEY_Z);
        static_assert(std::to_underlying(Key::End) == KEY_END);
        static_assert(std::to_underlying(Key::F12) == KEY_F12);
        static_assert(std::to_underlying(Key::NumpadEqual) == KEY_KP_EQUAL);
        static_assert(std::to_underlying(Key::Menu) == KEY_KB_MENU);

        bool isMouseButton(int code) { return code <= MOUSE_BUTTON_EXTRA; }

        bool goesDown(int code)
        {
            return isMouseButton(code) ? IsMouseButtonPressed(code) : IsKeyPressed(code);
        }

        bool goesUp(int code)
        {
            return isMouseButton(code) ? IsMouseButtonReleased(code) : IsKeyReleased(code);
        }

        // raylib compares the state of a key between two frames, and misses a press shorter than a frame.
        // Its queue has every press of the keyboard. It has none for the mouse.
        void addShortPresses(KeyChanges& changes)
        {
            while (const int code = GetKeyPressed())
            {
                if (code >= static_cast<int>(keyCount) || goesDown(code)) continue;
                changes.pressed.set(code);
                changes.released.set(code);
            }
        }

        KeyChanges changesThisFrame()
        {
            KeyChanges changes;
            for (std::size_t i = 0; i < keyCount; ++i)
            {
                const int code = static_cast<int>(i);
                changes.pressed[i]  = goesDown(code);
                changes.released[i] = goesUp(code);
            }
            addShortPresses(changes);
            return changes;
        }

        const KeyChanges& currentChanges() { return insideFixedStep ? pendingChanges : frameChanges; }
    }

    Vector2 Input::mousePosition()
    {
        const ::Vector2 position = GetMousePosition();
        return { position.x, position.y };
    }

    bool Input::isPressing(Key key)
    {
        const int code = std::to_underlying(key);
        return isMouseButton(code) ? IsMouseButtonDown(code) : IsKeyDown(code);
    }

    bool Input::hasPressed(Key key)
    {
        return currentChanges().pressed[std::to_underlying(key)];
    }

    bool Input::hasReleased(Key key)
    {
        return currentChanges().released[std::to_underlying(key)];
    }

    void fixed_step_input::capture()
    {
        frameChanges = changesThisFrame();
        pendingChanges.pressed  |= frameChanges.pressed;
        pendingChanges.released |= frameChanges.released;
    }

    void fixed_step_input::beginStep()
    {
        insideFixedStep = true;
    }

    void fixed_step_input::endStep()
    {
        insideFixedStep = false;
        pendingChanges = {};
    }
}
