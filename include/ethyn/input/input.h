#pragma once

#include <ethyn/input/key.h>
#include <ethyn/math/vector2.h>

namespace ethyn
{
    class Input
    {
    public:
        Input() = delete;

        static Vector2 mousePosition();   // Window coordinates, see Render::toLocal

        static bool isPressing(Key key);
        static bool hasPressed(Key key);
        static bool hasReleased(Key key);
    };
}
