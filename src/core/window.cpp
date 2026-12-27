#include <ethyn/core/window.h>

#include <stdexcept>

#include <raylib.h>

namespace ethyn
{
    Window::Window(const char* title, int width, int height, bool resizable)
    {
        if (IsWindowReady())
            throw std::logic_error("ethyn::Window: a window is already open (only one is supported)");

        if (resizable) SetConfigFlags(FLAG_WINDOW_RESIZABLE);
        InitWindow(width, height, title);

        if (!IsWindowReady())
            throw std::runtime_error("ethyn::Window: failed to create the window");
    }

    Window::~Window()
    {
        close();
    }

    void Window::close()
    {
        if (!open_) return;

        surface_.clear();
        CloseWindow();
        open_ = false;
    }

    int Window::width() const { return GetScreenWidth(); }
    int Window::height() const { return GetScreenHeight(); }

    bool Window::shouldClose() const
    {
        return WindowShouldClose();
    }
}
