#include <cstdio>
#include <exception>

#include <ethyn/ethyn.h>

#include "demo/demo_scene.h"

int main()
{
    try
    {
        ethyn::Window window("Ethyn demo", 1280, 720, true);

        auto& render = window.surface().add<ethyn::Render>(1280, 720);
        render.setClearColor(ethyn::Color{ 150, 185, 220, 255 });
        render.setScene<DemoScene>();
        render.onResize = [&render](int width, int height) {
            render.resizeTexture(width, height);
        };

        ethyn::Engine engine(window);
        return engine.run();
    }
    catch (const std::exception& e)
    {
        std::fprintf(stderr, "Fatal: %s\n", e.what());
        return 1;
    }
}
