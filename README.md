# Ethyn

A small C++20 engine for 2D and 3D games, built on top of [raylib](https://github.com/raysan5/raylib).

Scenes are made of actors, and actors are made of modules: a model, a camera, a light, a physics body, or your own.
raylib stays an implementation detail, a game only ever includes Ethyn.

The engine is a work in progress: its API can still change between two commits.

## Requirements

- CMake 3.20 or newer
- A C++20 compiler (tested on Linux with GCC 13 and Clang 18)
- raylib 6.0, downloaded and built by CMake when it is not installed

On Linux, building raylib needs the X11 and OpenGL headers. On Debian and Ubuntu:

```sh
sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev
```

## Installation

Add Ethyn to the `CMakeLists.txt` of your game:

```cmake
cmake_minimum_required(VERSION 3.20)
project(my_game LANGUAGES C CXX)

include(FetchContent)
FetchContent_Declare(
    ethyn
    GIT_REPOSITORY https://github.com/XernasDev/Ethyn.git
    GIT_TAG        master   # Or a commit hash, to stay on a known version
)
FetchContent_MakeAvailable(ethyn)

add_executable(my_game main.cpp)
target_link_libraries(my_game PRIVATE ethyn::ethyn)
```

With a local copy or a git submodule, replace the `FetchContent` lines with `add_subdirectory(path/to/ethyn)`.

## First program

A cube that turns when the space bar is held:

```cpp
#include <ethyn/ethyn.h>

class Spin : public ethyn::Module
{
public:
    void onUpdate(float dt) override
    {
        if (ethyn::Input::isPressing(ethyn::Key::Space)) angle_ += 90.0f * dt;
        actor().transform.rotation = ethyn::Quaternion::fromEuler(0.0f, angle_, 0.0f);
    }

private:
    float angle_ = 30.0f;
};

class MyScene : public ethyn::Scene
{
public:
    void onAttach(ethyn::Render&) override
    {
        ethyn::Actor& camera = add("Camera");
        camera.transform.position = { 0.0f, 2.0f, 4.0f };
        camera.transform.lookAt({ 0.0f, 0.0f, 0.0f });
        camera.add<ethyn::Camera>(ethyn::Projection::perspective(60.0f));

        ethyn::Actor& lamp = add("Lamp");
        lamp.transform.position = { 3.0f, 5.0f, 4.0f };
        lamp.add<ethyn::LightSource>();

        ethyn::Actor& cube = add("Cube");
        cube.add<ethyn::RenderingModule>(ethyn::Model::cube(1.0f),
                                         ethyn::ColorMaterial(ethyn::colors::orange, ethyn::Shader::lit()));
        cube.add<Spin>();
    }
};

int main()
{
    ethyn::Window window("My game", 1280, 720);

    auto& render = window.surface().add<ethyn::Render>(1280, 720);
    render.setScene<MyScene>();

    ethyn::Engine engine(window);
    return engine.run();
}
```

Then build it and run it:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/my_game
```

## Demo and tests

```sh
git clone https://github.com/XernasDev/Ethyn.git
cd Ethyn
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

./build/ethyn_test         # The demo
ctest --test-dir build     # The physics checks, without a window
```

The demo is a single scene that shows what the engine can do: physics, custom shaders, sound, several cameras, a HUD.
Its code is in [`test/demo`](test/demo), with one file per subject, and is the best place to see how each part is used.

Both are only built when Ethyn is the main project. The CMake options `ETHYN_BUILD_DEMO` and `ETHYN_BUILD_TESTS` change that.

## Project layout

| Folder | Content |
|---|---|
| `include/ethyn` | Public headers. `ethyn/ethyn.h` includes all of them |
| `src` | Implementation, in the same folders as the public headers |
| `src/rendering/shaders` | GLSL shaders of the engine, embedded in the library at build time |
| `test` | Demo, its assets, and physics checks |

## License

Ethyn is licensed under the [GNU Affero General Public License v3.0](LICENSE).
