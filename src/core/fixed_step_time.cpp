#include "core/fixed_step_time.h"

namespace ethyn
{
    namespace
    {
        float stepFraction = 0.0f;
    }

    void fixed_step_time::setFraction(float fraction) { stepFraction = fraction; }
    float fixed_step_time::fraction() { return stepFraction; }
}
