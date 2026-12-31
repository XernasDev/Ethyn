#pragma once

#include <optional>

#include <ethyn/rendering/render.h>

namespace ethyn
{
    class Window
    {
    public:
        Window(const char* title, int width, int height, bool resizable = false);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        Render& render() { return *render_; }   // Fills the window and follows its size
        const Render& render() const { return *render_; }

        int width() const;
        int height() const;
        bool shouldClose() const;

        // Callable from anywhere, takes the size of the monitor and gives the window its own back
        static void setFullscreen(bool fullscreen);
        static bool isFullscreen();

    private:
        std::optional<Render> render_;   // Only exists while the window is open
    };
}
