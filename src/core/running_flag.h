#pragma once

namespace ethyn
{
    // True for as long as this object lives, even when an exception ends the scope.
    class RunningFlag
    {
    public:
        explicit RunningFlag(bool& flag) : flag_(flag) { flag_ = true; }
        ~RunningFlag() { flag_ = false; }

        RunningFlag(const RunningFlag&) = delete;
        RunningFlag& operator=(const RunningFlag&) = delete;

    private:
        bool& flag_;
    };
}
