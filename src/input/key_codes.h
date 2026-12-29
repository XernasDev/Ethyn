#pragma once

#include <utility>

#include <raylib.h>

#include <ethyn/input/gamepad_button.h>
#include <ethyn/input/key.h>

namespace ethyn
{
    // Key values match raylib's, which numbers mouse buttons separately from the keyboard.
    static_assert(std::to_underlying(Key::MouseForward) == MOUSE_BUTTON_EXTRA);
    static_assert(std::to_underlying(Key::Num9) == KEY_NINE);
    static_assert(std::to_underlying(Key::Z) == KEY_Z);
    static_assert(std::to_underlying(Key::Grave) == KEY_GRAVE);
    static_assert(std::to_underlying(Key::End) == KEY_END);
    static_assert(std::to_underlying(Key::Pause) == KEY_PAUSE);
    static_assert(std::to_underlying(Key::F12) == KEY_F12);
    static_assert(std::to_underlying(Key::Numpad9) == KEY_KP_9);
    static_assert(std::to_underlying(Key::NumpadEqual) == KEY_KP_EQUAL);
    static_assert(std::to_underlying(Key::Menu) == KEY_KB_MENU);

    static_assert(std::to_underlying(GamepadButton::DpadLeft) == GAMEPAD_BUTTON_LEFT_FACE_LEFT);
    static_assert(std::to_underlying(GamepadButton::X) == GAMEPAD_BUTTON_RIGHT_FACE_LEFT);
    static_assert(std::to_underlying(GamepadButton::RightTrigger) == GAMEPAD_BUTTON_RIGHT_TRIGGER_2);
    static_assert(std::to_underlying(GamepadButton::RightStick) == GAMEPAD_BUTTON_RIGHT_THUMB);

    inline bool isMouseButton(int code) { return code <= MOUSE_BUTTON_EXTRA; }

    inline bool isDown(int code) { return isMouseButton(code) ? IsMouseButtonDown(code) : IsKeyDown(code); }
    inline bool goesDown(int code) { return isMouseButton(code) ? IsMouseButtonPressed(code) : IsKeyPressed(code); }
    inline bool goesUp(int code) { return isMouseButton(code) ? IsMouseButtonReleased(code) : IsKeyReleased(code); }
}
