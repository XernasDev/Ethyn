#pragma once

namespace ethyn
{
    // Letters and punctuation are physical positions on a US keyboard: Key::W is the Z key on AZERTY.
    enum class Key
    {
        MouseLeft    = 0,
        MouseRight   = 1,
        MouseMiddle  = 2,
        MouseBack    = 3,
        MouseForward = 4,

        Space = 32,

        Apostrophe   = 39,
        Comma        = 44,
        Minus        = 45,
        Period       = 46,
        Slash        = 47,
        Semicolon    = 59,
        Equal        = 61,
        LeftBracket  = 91,
        Backslash    = 92,
        RightBracket = 93,
        Grave        = 96,

        Num0 = 48, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,

        A = 65, B, C, D, E, F, G, H, I, J, K, L, M,
        N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

        Escape    = 256,
        Enter     = 257,
        Tab       = 258,
        Backspace = 259,
        Insert    = 260,
        Delete    = 261,

        ArrowRight = 262,
        ArrowLeft  = 263,
        ArrowDown  = 264,
        ArrowUp    = 265,

        PageUp   = 266,
        PageDown = 267,
        Home     = 268,
        End      = 269,

        CapsLock    = 280,   // isPressing stays true as long as the lock is on, same for NumLock
        ScrollLock  = 281,
        NumLock     = 282,
        PrintScreen = 283,
        Pause       = 284,

        F1 = 290, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

        Numpad0 = 320, Numpad1, Numpad2, Numpad3, Numpad4, Numpad5, Numpad6, Numpad7, Numpad8, Numpad9,

        NumpadDecimal  = 330,
        NumpadDivide   = 331,
        NumpadMultiply = 332,
        NumpadSubtract = 333,
        NumpadAdd      = 334,
        NumpadEnter    = 335,
        NumpadEqual    = 336,

        LeftShift    = 340,
        LeftControl  = 341,
        LeftAlt      = 342,
        LeftSuper    = 343,
        RightShift   = 344,
        RightControl = 345,
        RightAlt     = 346,
        RightSuper   = 347,
        Menu         = 348
    };
}
