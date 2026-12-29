#pragma once

#include <ethyn/ethyn.h>

#include "demo/hud/height_chart.h"
#include "demo/hud/pause.h"
#include "demo/world/coins.h"

// The interface, in pixels, on its own layer and with its own camera.

inline void addHelp(ethyn::Actor& hud)
{
    ethyn::Actor& help = hud.addChild("Help");
    help.transform.position = { 20.0f, 614.0f, 0.0f };

    auto& text = help.add<ethyn::Text>("WASD, left stick: walk\nSpace, A: jump\nMiddle click, right stick: look around\nEnter: change the name\nClicks: add, remove a block\nTab: change camera\nF11: fullscreen\nEscape: quit", 20.0f, ethyn::colors::white);
    text.setAlignment(ethyn::TextAlignment::Left);
}

inline void addHud(ethyn::Scene& scene)
{
    constexpr int hudLayer = 1;

    ethyn::Actor& hud = scene.add("Hud");
    hud.layer = hudLayer;
    hud.add<ethyn::Camera>(ethyn::Projection::screen(), hudLayer);

    const ethyn::Color panelColor { 0, 0, 0, 110 };
    addCoinPanel(hud, panelColor);
    addHeightChart(hud, panelColor);
    addHelp(hud);
    addPause(hud);
}
