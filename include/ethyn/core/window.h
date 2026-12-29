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

        // Callable from anywhere, takes the size of the monitor and gives the window its own back
        static void setFullscreen(bool fullscreen);
        static bool isFullscreen();

    private:
        Surface surface_;
    };
}
