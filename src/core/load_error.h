#pragma once

#include <expected>
#include <string>

#include <raylib.h>

#include <ethyn/core/error.h>

namespace ethyn
{
    // Also written to the console: the exception thrown by std::expected::value() does not show the message.
    inline std::unexpected<Error> loadError(const std::string& message)
    {
        TraceLog(LOG_WARNING, "%s", message.c_str());
        return std::unexpected(Error{ message });
    }
}
