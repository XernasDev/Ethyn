#pragma once

#include <utility>

namespace ethyn
{
    inline constexpr float lineHeight       = 1.2f;    // Relative to the font size
    inline constexpr float defaultPixelSize = 64.0f;   // When the size on screen is unknown

    inline constexpr int atlasSizes[] = { 16, 24, 32, 48, 64, 96, 128 };
    inline constexpr int smallestExactSize = 8;

    inline constexpr std::pair<int, int> supportedCodepointRanges[] = {
        { 0x0020, 0x007E },   // ASCII
        { 0x00A0, 0x017F },   // accented Latin letters
        { 0x2010, 0x2026 },   // typographic punctuation
        { 0x20A0, 0x20BF },   // currencies
    };
}
