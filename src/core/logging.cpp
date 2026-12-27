#include "core/logging.h"

#include <raylib.h>

namespace ethyn
{
    namespace
    {
        int logLevel = LOG_WARNING;
    }

    void logging::setDebug(bool debug)
    {
        logLevel = debug ? LOG_WARNING : LOG_FATAL;   // raylib only exits on a fatal error if it can write it
        apply();
    }

    void logging::apply() { SetTraceLogLevel(logLevel); }
}
