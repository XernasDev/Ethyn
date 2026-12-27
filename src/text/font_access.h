#pragma once

#include <raylib.h>

#include <ethyn/text/font.h>

namespace ethyn
{
    struct FontAccess
    {
        // Whole sizes get their own atlas and stay sharp, the others share a few larger ones: a zoom
        // would create one atlas per frame otherwise.
        static ::Font atlas(const Font& font, float pixelSize);
        static float spacing(const Font& font);   // In pixels of the atlas
    };
}
