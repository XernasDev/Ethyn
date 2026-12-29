#pragma once

#include <array>
#include <bitset>
#include <cstddef>
#include <string>
#include <utility>

#include <ethyn/input/gamepad_button.h>
#include <ethyn/input/key.h>
#include <ethyn/math/vector2.h>

#include "input/constants.h"

namespace ethyn
{
    inline constexpr std::size_t keyCount           = std::to_underlying(Key::Menu) + 1;
    inline constexpr std::size_t gamepadButtonCount = std::to_underlying(GamepadButton::RightStick) + 1;

    // Everything that happened during a period of time, by opposition to what is being held.
    struct InputEvents
    {
        std::bitset<keyCount> pressedKeys;
        std::bitset<keyCount> releasedKeys;

        std::array<std::bitset<gamepadButtonCount>, gamepadCount> pressedButtons;
        std::array<std::bitset<gamepadButtonCount>, gamepadCount> releasedButtons;

        Vector2 mouseMovement;
        float mouseScroll = 0.0f;

        std::string typedText;
        int erasedCharacters = 0;

        static const InputEvents& current();   // Since the last frame, or the last fixed step inside of one

        void add(const InputEvents& next);
    };
}
