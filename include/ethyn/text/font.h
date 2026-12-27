#pragma once

#include <memory>
#include <string>

#include <ethyn/math/vector2.h>

namespace ethyn
{
    // Lightweight handle, shared like Texture. A default Font is the built-in one, without œ nor €.
    class Font
    {
    public:
        Font() = default;

        static Font load(const std::string& path);

        Vector2 measure(const std::string& text, float size) const;

    private:
        friend struct FontAccess;
        struct Data;

        std::shared_ptr<const Data> data_;
    };
}
