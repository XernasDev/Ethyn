#pragma once

namespace ethyn
{
    // True for as long as this object lives, even when an exception ends the scope.
    class RunningFlag
    {
    public:
        explicit RunningFlag(bool& flag) : flag_(flag), previous_(flag) { flag_ = true; }
        ~RunningFlag() { flag_ = previous_; }

        RunningFlag(const RunningFlag&) = delete;
        RunningFlag& operator=(const RunningFlag&) = delete;

    private:
        bool& flag_;
        bool previous_;
    };
}
