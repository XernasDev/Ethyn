#pragma once

#include <ethyn/ethyn.h>

#include "demo/hud/hud.h"
#include "demo/player/cameras.h"
#include "demo/player/player.h"
#include "demo/world/bouncing_ball.h"
#include "demo/world/coins.h"
#include "demo/world/computer.h"
#include "demo/world/crates.h"
#include "demo/world/energy_orbs.h"
#include "demo/world/flag.h"
#include "demo/world/landscape.h"
#include "demo/world/lights.h"
#include "demo/world/machines.h"
#include "demo/world/shelf.h"

class WindowKeys : public ethyn::Module
{
public:
    WindowKeys() { runsWhenPaused = true; }

    void onInput() override
    {
        if (ethyn::Input::hasPressed(ethyn::Key::Escape)) ethyn::Engine::stop();
        if (ethyn::Input::hasPressed(ethyn::Key::F11)) ethyn::Window::setFullscreen(!ethyn::Window::isFullscreen());
    }
};

// Everything the engine can do, in one scene. Each line below has its own file, in world/, player/ or hud/.
class DemoScene : public ethyn::Scene
{
public:
    void onAttach(ethyn::Render&) override
    {
        const ethyn::Sound bounce = ethyn::Sound::load(ETHYN_TEST_ASSETS "/sounds/bounce.wav").value();

        addLights(*this);
        addLandscape(*this);
        addMachines(*this, bounce);
        addEnergyOrbs(*this);
        addFlag(*this);
        addCrates(*this);
        addShelf(*this);
        addComputer(*this);
        addCoins(*this, bounce);
        addBouncingBall(*this, bounce);

        ethyn::Actor& player = addPlayer(*this, bounce);
        addCameras(*this, player);

        addHud(*this);
        add("Window keys").add<WindowKeys>();
    }
};
