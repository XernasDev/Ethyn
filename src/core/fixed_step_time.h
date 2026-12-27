#pragma once

// How far the frame is between the last fixed step and the next one, from 0 to 1.
namespace ethyn::fixed_step_time
{
    void setFraction(float fraction);
    float fraction();
}
