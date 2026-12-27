#pragma once

// A frame can run zero or several fixed steps. Presses and releases are kept until
// the next step, so that Scene::fixedUpdate sees each of them exactly once.
namespace ethyn::fixed_step_input
{
    void capture();   // Once per frame, before the fixed steps
    void beginStep();
    void endStep();
}
