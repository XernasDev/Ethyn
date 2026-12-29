#pragma once

namespace ethyn
{
    // Names of an Xbox controller: A is Cross on a PlayStation one.
    enum class GamepadButton
    {
        DpadUp    = 1,
        DpadRight = 2,
        DpadDown  = 3,
        DpadLeft  = 4,

        Y = 5,
        B = 6,
        A = 7,
        X = 8,

        LeftBumper   = 9,
        LeftTrigger  = 10,
        RightBumper  = 11,
        RightTrigger = 12,

        Back  = 13,
        Guide = 14,
        Start = 15,

        LeftStick  = 16,
        RightStick = 17
    };
}
