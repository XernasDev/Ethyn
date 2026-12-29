#pragma once

#include <ethyn/ethyn.h>

#include "demo/hud/hud.h"
#include "demo/player/cameras.h"
#include "demo/player/player.h"
#include "demo/world/coins.h"
#include "demo/world/energy_orbs.h"
#include "demo/world/flag.h"
#include "demo/world/landscape.h"
#include "demo/world/lights.h"
#include "demo/world/machines.h"

class QuitKey : public ethyn::Module
{
public:
    QuitKey() { runsWhenPaused = true; }

    void onInput() override
    {
        if (ethyn::Input::hasPressed(ethyn::Key::Escape)) ethyn::Engine::stop();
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
        addCoins(*this, bounce);

        ethyn::Actor& player = addPlayer(*this, bounce);
        addCameras(*this, player);

        addHud(*this);
        add("Quit").add<QuitKey>();
    }
};
