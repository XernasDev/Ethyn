#include "input/input_events.h"

#include <raylib.h>

#include "input/fixed_step_input.h"
#include "input/key_codes.h"

namespace ethyn
{
    namespace
    {
        InputEvents frameEvents;
        InputEvents pendingEvents;   // Since the last fixed step
        bool insideFixedStep = false;

        // raylib compares the state of a key between two frames, and misses a press shorter than a frame.
        // Its queue has every press of the keyboard. It has none for the mouse and the gamepads.
        void readKeyboardQueue(InputEvents& events)
        {
            while (const int code = GetKeyPressed())
            {
                if (code == KEY_BACKSPACE) ++events.erasedCharacters;
                if (code >= static_cast<int>(keyCount) || goesDown(code)) continue;
                events.pressedKeys.set(code);
                events.releasedKeys.set(code);
            }
        }

        void readKeys(InputEvents& events)
        {
            for (std::size_t i = 0; i < keyCount; ++i)
            {
                const int code = static_cast<int>(i);
                events.pressedKeys[i]  = goesDown(code);
                events.releasedKeys[i] = goesUp(code);
            }
            readKeyboardQueue(events);
        }

        void readText(InputEvents& events)
        {
            while (const int codepoint = GetCharPressed())
            {
                int byteCount = 0;
                const char* bytes = CodepointToUTF8(codepoint, &byteCount);
                events.typedText.append(bytes, byteCount);
            }
            if (IsKeyPressedRepeat(KEY_BACKSPACE)) ++events.erasedCharacters;
        }

        void readMouse(InputEvents& events)
        {
            const ::Vector2 movement = GetMouseDelta();
            events.mouseMovement = { movement.x, movement.y };
            events.mouseScroll   = GetMouseWheelMoveV().y;
        }

        std::bitset<gamepadButtonCount> pressedButtonsOf(int gamepad)
        {
            std::bitset<gamepadButtonCount> pressed;
            for (std::size_t i = 0; i < gamepadButtonCount; ++i)
                pressed[i] = IsGamepadButtonDown(gamepad, static_cast<int>(i));
            return pressed;
        }

        // raylib never releases the buttons of a gamepad unplugged while they are held.
        void readGamepads(InputEvents& events)
        {
            static std::array<std::bitset<gamepadButtonCount>, gamepadCount> held;

            for (int gamepad = 0; gamepad < gamepadCount; ++gamepad)
            {
                const auto pressed = pressedButtonsOf(gamepad);
                events.pressedButtons[gamepad]  = pressed & ~held[gamepad];
                events.releasedButtons[gamepad] = held[gamepad] & ~pressed;
                held[gamepad] = pressed;
            }
        }

        InputEvents eventsThisFrame()
        {
            InputEvents events;
            readKeys(events);
            readText(events);
            readMouse(events);
            readGamepads(events);
            return events;
        }
    }

    const InputEvents& InputEvents::current()
    {
        return insideFixedStep ? pendingEvents : frameEvents;
    }

    void InputEvents::add(const InputEvents& next)
    {
        pressedKeys  |= next.pressedKeys;
        releasedKeys |= next.releasedKeys;

        for (int gamepad = 0; gamepad < gamepadCount; ++gamepad)
        {
            pressedButtons[gamepad]  |= next.pressedButtons[gamepad];
            releasedButtons[gamepad] |= next.releasedButtons[gamepad];
        }

        mouseMovement = mouseMovement + next.mouseMovement;
        mouseScroll += next.mouseScroll;

        typedText += next.typedText;
        erasedCharacters += next.erasedCharacters;
    }

    void fixed_step_input::capture()
    {
        frameEvents = eventsThisFrame();
        pendingEvents.add(frameEvents);
    }

    void fixed_step_input::beginStep()
    {
        insideFixedStep = true;
    }

    void fixed_step_input::endStep()
    {
        insideFixedStep = false;
        pendingEvents = {};
    }
}
