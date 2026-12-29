#pragma once

#include <string>

#include <ethyn/input/cursor.h>
#include <ethyn/input/gamepad_button.h>
#include <ethyn/input/key.h>
#include <ethyn/math/vector2.h>

namespace ethyn
{
    class Input
    {
    public:
        Input() = delete;

        static constexpr int anyGamepad = -1;

        static bool isPressing(Key key);
        static bool hasPressed(Key key);
        static bool hasReleased(Key key);

        static Vector2 mousePosition();   // Window coordinates, see Render::toLocal
        static Vector2 mouseMovement();   // In pixels, Y goes down
        static float mouseScroll();       // In notches, positive when scrolling up
        static void setCursor(Cursor cursor);

        static const std::string& typedText();     // UTF-8, follows the keyboard layout
        static void typeInto(std::string& text);   // Adds the typed text, Backspace erases the last character

        // Gamepads are numbered from 0 to 3.
        static bool hasGamepad(int gamepad = anyGamepad);
        static bool isPressing(GamepadButton button, int gamepad = anyGamepad);
        static bool hasPressed(GamepadButton button, int gamepad = anyGamepad);
        static bool hasReleased(GamepadButton button, int gamepad = anyGamepad);

        static Vector2 leftStick(int gamepad = anyGamepad);   // Length from 0 to 1, Y goes down
        static Vector2 rightStick(int gamepad = anyGamepad);
        static float leftTrigger(int gamepad = anyGamepad);   // From 0 to 1
        static float rightTrigger(int gamepad = anyGamepad);
    };
}
