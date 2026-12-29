#pragma once

namespace ethyn
{
    enum class Cursor
    {
        Visible,
        Hidden,
        Locked   // Hidden and kept in the window: read Input::mouseMovement, the position means nothing
    };
}
