#pragma once

namespace ethyn
{
    // Letters are physical positions on a US keyboard: Key::W is the Z key on AZERTY.
    enum class Key
    {
        MouseLeft   = 0,
        MouseRight  = 1,
        MouseMiddle = 2,

        Space = 32,

        Num0 = 48, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,

        A = 65, B, C, D, E, F, G, H, I, J, K, L, M,
        N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

        Escape    = 256,
        Enter     = 257,
        Tab       = 258,
        Backspace = 259,
        Delete    = 261,

        ArrowRight = 262,
        ArrowLeft  = 263,
        ArrowDown  = 264,
        ArrowUp    = 265,

        F1 = 290, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

        LeftShift    = 340,
        LeftControl  = 341,
        LeftAlt      = 342,
        RightShift   = 344,
        RightControl = 345,
        RightAlt     = 346
    };
}
