#pragma once

#include <ethyn/ethyn.h>

// The same module pauses the scene and resumes it, because it keeps running in between.
class PauseKey : public ethyn::Module
{
public:
    explicit PauseKey(ethyn::Text& message)
        : message_(message)
    {
        runsWhenPaused = true;
    }

    void onStart() override { message_.active = false; }

    void onInput() override
    {
        if (!ethyn::Input::hasPressed(ethyn::Key::F9)) return;

        ethyn::Render& render = scene().render();
        render.setPaused(!render.isPaused());
        message_.active = render.isPaused();
    }

private:
    ethyn::Text& message_;
};

inline void addPause(ethyn::Actor& hud)
{
    ethyn::Actor& message = hud.addChild("Pause message");
    message.transform.position = { 640.0f, 180.0f, 0.0f };
    auto& messageText = message.add<ethyn::Text>("Paused", 60.0f, ethyn::colors::white);

    ethyn::Actor& help = hud.addChild("Pause help");
    help.transform.position = { 1260.0f, 698.0f, 0.0f };
    auto& helpText = help.add<ethyn::Text>("F9: pause", 20.0f, ethyn::colors::white);
    helpText.setAlignment(ethyn::TextAlignment::Right);

    hud.add<PauseKey>(messageText);
}
