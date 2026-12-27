#pragma once

#include <stdexcept>
#include <string>

#include <raylib.h>

namespace ethyn
{
    inline void requireWindow(const std::string& className)
    {
        if (!IsWindowReady())
            throw std::logic_error("ethyn::" + className + ": create the Window first");
    }
}
