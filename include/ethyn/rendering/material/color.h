#pragma once

#include <cstdint>

namespace ethyn
{
    struct Color
    {
        std::uint8_t r = 0;
        std::uint8_t g = 0;
        std::uint8_t b = 0;
        std::uint8_t a = 255;
    };

    namespace colors
    {
        inline constexpr Color blank      {   0,   0,   0,   0 };
        inline constexpr Color white      { 255, 255, 255 };
        inline constexpr Color rayWhite   { 245, 245, 245 };
        inline constexpr Color lightGray  { 200, 200, 200 };
        inline constexpr Color gray       { 130, 130, 130 };
        inline constexpr Color darkGray   {  80,  80,  80 };
        inline constexpr Color black      {   0,   0,   0 };
        inline constexpr Color yellow     { 253, 249,   0 };
        inline constexpr Color gold       { 255, 203,   0 };
        inline constexpr Color orange     { 255, 161,   0 };
        inline constexpr Color pink       { 255, 109, 194 };
        inline constexpr Color red        { 230,  41,  55 };
        inline constexpr Color maroon     { 190,  33,  55 };
        inline constexpr Color green      {   0, 228,  48 };
        inline constexpr Color lime       {   0, 158,  47 };
        inline constexpr Color darkGreen  {   0, 117,  44 };
        inline constexpr Color skyBlue    { 102, 191, 255 };
        inline constexpr Color blue       {   0, 121, 241 };
        inline constexpr Color darkBlue   {   0,  82, 172 };
        inline constexpr Color purple     { 200, 122, 255 };
        inline constexpr Color violet     { 135,  60, 190 };
        inline constexpr Color darkPurple { 112,  31, 126 };
        inline constexpr Color beige      { 211, 176, 131 };
        inline constexpr Color brown      { 127, 106,  79 };
        inline constexpr Color darkBrown  {  76,  63,  47 };
        inline constexpr Color magenta    { 255,   0, 255 };
    }
}
