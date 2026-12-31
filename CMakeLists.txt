cmake_minimum_required(VERSION 3.20)
project(ethyn VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- raylib: use the installed one, otherwise download and build it ---------
find_package(raylib 6.0 QUIET)
if(NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG        6.0
        GIT_SHALLOW    ON
    )
    set(BUILD_EXAMPLES OFF CACHE INTERNAL "")
    FetchContent_MakeAvailable(raylib)
endif()

# --- engine shaders: copied into a header, so that a game has no file to ship ---
set(ETHYN_SHADERS ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/shaders)
set(ETHYN_GENERATED ${CMAKE_CURRENT_BINARY_DIR}/generated)

foreach(shader vertex/header vertex/default fragment/header fragment/flat fragment/lit fragment/straight_alpha)
    string(REPLACE "/" "_" variable ${shader})
    string(TOUPPER ${variable} variable)
    file(READ ${ETHYN_SHADERS}/${shader}.glsl ${variable})
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${ETHYN_SHADERS}/${shader}.glsl)
endforeach()
configure_file(${ETHYN_SHADERS}/shader_sources.h.in ${ETHYN_GENERATED}/rendering/shaders/shader_sources.h @ONLY)

# --- engine library ---------------------------------------------------------
add_library(ethyn STATIC
    src/core/engine.cpp
    src/core/fixed_step_time.cpp
    src/core/logging.cpp
    src/core/window.cpp

    src/ecs/actor.cpp
    src/ecs/module.cpp
    src/ecs/scene.cpp

    src/math/quaternion.cpp
    src/math/transform.cpp

    src/input/gamepad.cpp
    src/input/input.cpp
    src/input/input_events.cpp

    src/audio/audio.cpp
    src/audio/mixer.cpp
    src/audio/placement.cpp
    src/audio/playback.cpp
    src/audio/sound.cpp
    src/audio/sound_source.cpp
    src/audio/voice.cpp

    src/physics/body.cpp
    src/physics/physics.cpp
    src/physics/trigger.cpp

    src/physics/simulation/body.cpp
    src/physics/simulation/collision.cpp
    src/physics/simulation/mobile_body.cpp
    src/physics/simulation/world.cpp

    src/text/font.cpp
    src/text/text.cpp
    src/text/text_layout.cpp

    src/rendering/camera.cpp
    src/rendering/image_pass.cpp
    src/rendering/matrices.cpp
    src/rendering/model.cpp
    src/rendering/multisampled_framebuffer.cpp
    src/rendering/render.cpp
    src/rendering/render_access.cpp
    src/rendering/render_data.cpp
    src/rendering/render_pass.cpp
    src/rendering/rendering_module.cpp
    src/rendering/scene_renderer.cpp
    src/rendering/shader.cpp
    src/rendering/shader_inputs.cpp
    src/rendering/shapes.cpp
    src/rendering/texture_framebuffer.cpp

    src/rendering/material/material.cpp
    src/rendering/material/texture.cpp
)

add_library(ethyn::ethyn ALIAS ethyn)

# Public headers need C++23, whatever the standard of the target project.
target_compile_features(ethyn PUBLIC cxx_std_23)

# raylib is an implementation detail: public headers must never include it.
target_include_directories(ethyn
    PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PRIVATE src ${ETHYN_GENERATED}
)
target_link_libraries(ethyn PRIVATE raylib)

if(MSVC)
    target_compile_options(ethyn PRIVATE /W4)
else()
    target_compile_options(ethyn PRIVATE -Wall -Wextra -Wpedantic -Wnon-virtual-dtor)
endif()

# --- demo / test application ------------------------------------------------
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(ETHYN_IS_TOP_LEVEL ON)
else()
    set(ETHYN_IS_TOP_LEVEL OFF)
endif()
option(ETHYN_BUILD_DEMO "Build the Ethyn demo" ${ETHYN_IS_TOP_LEVEL})

if(ETHYN_BUILD_DEMO)
    add_executable(ethyn_test test/app.cpp)
    target_include_directories(ethyn_test PRIVATE test)
    target_link_libraries(ethyn_test PRIVATE ethyn::ethyn)
    target_compile_definitions(ethyn_test PRIVATE ETHYN_TEST_ASSETS="${CMAKE_CURRENT_SOURCE_DIR}/test/assets")
endif()

# --- physics checks, no window needed ----------------------------------------
option(ETHYN_BUILD_TESTS "Build the Ethyn physics checks" ${ETHYN_IS_TOP_LEVEL})

if(ETHYN_BUILD_TESTS)
    enable_testing()
    add_executable(ethyn_physics_test test/physics/physics_test.cpp)
    target_include_directories(ethyn_physics_test PRIVATE src test)
    target_link_libraries(ethyn_physics_test PRIVATE ethyn::ethyn)
    add_test(NAME physics COMMAND ethyn_physics_test)
endif()
