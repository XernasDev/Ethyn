#pragma once

#include <string>

#include <raylib.h>

#include <ethyn/math/vector2.h>
#include <ethyn/text/text.h>

#include "rendering/model_access.h"

namespace ethyn
{
    // In pixels of the atlas, centered vertically on the origin.
    struct TextLayout
    {
        Geometry geometry;
        Vector2 size;
    };

    TextLayout layoutText(const ::Font& atlas, float spacing, const std::string& text, TextAlignment alignment);
}
