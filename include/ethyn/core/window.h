#pragma once

#include <ethyn/core/surface.h>

namespace ethyn
{
    class Window
    {
    public:
        Window(const char* title, int width, int height, bool resizable = false);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        Surface& surface() { return surface_; }
        const Surface& surface() const { return surface_; }

        int width() const;
        int height() const;
        bool shouldClose() const;

    private:
        Surface surface_;
    };
}
