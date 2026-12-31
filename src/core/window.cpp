#include <ethyn/core/window.h>

#include <stdexcept>

#include <raylib.h>

#include "core/logging.h"
#include "core/require_window.h"
#include "rendering/render_access.h"

namespace ethyn
{
    Window::Window(const char* title, int width, int height, bool resizable)
    {
        if (IsWindowReady())
            throw std::logic_error("ethyn::Window: a window is already open (only one is supported)");

        logging::apply();
        if (resizable) SetConfigFlags(FLAG_WINDOW_RESIZABLE);
        InitWindow(width, height, title);

        if (!IsWindowReady())
            throw std::runtime_error("ethyn::Window: failed to create the window");

        SetExitKey(KEY_NULL);   // raylib closes the window on Escape by default
        render_.emplace(width, height);
    }

    Window::~Window()
    {
        RenderAccess::clearAll();   // The scenes release their resources while the window still exists
        render_.reset();
        CloseWindow();
    }

    int Window::width() const { return GetScreenWidth(); }
    int Window::height() const { return GetScreenHeight(); }

    bool Window::shouldClose() const
    {
        return WindowShouldClose();
    }

    void Window::setFullscreen(bool fullscreen)
    {
        requireWindow("Window");
        if (fullscreen != isFullscreen()) ToggleFullscreen();
    }

    bool Window::isFullscreen() { return IsWindowFullscreen(); }
}
