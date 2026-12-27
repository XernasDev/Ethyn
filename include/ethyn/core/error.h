#pragma once

#include <string>

namespace ethyn
{
    // Why a file could not be loaded.
    struct Error
    {
        std::string message;
    };
}
