#pragma once

#include <string>

#include <ethyn/ethyn.h>

// The name above the player. Enter starts and ends its edition.
class NameTag : public ethyn::Module
{
public:
    void onStart() override
    {
        text_ = actor().get<ethyn::Text>();
        name_ = text_->content();
    }

    void onInput() override
    {
        if (ethyn::Input::hasPressed(ethyn::Key::Enter) || ethyn::Input::hasPressed(ethyn::Key::NumpadEnter))
            editing_ = !editing_;
        else if (editing_)
            ethyn::Input::typeInto(name_);
        else
            return;

        text_->setContent(editing_ ? name_ + "_" : name_);
    }

    bool isEditing() const { return editing_; }

private:
    ethyn::Text* text_ = nullptr;
    std::string name_;
    bool editing_ = false;
};

inline void addNameTag(ethyn::Actor& player)
{
    ethyn::Actor& tag = player.addChild("Name tag");
    tag.transform.position.y = 1.2f;
    tag.add<ethyn::Text>("Player", 0.4f, ethyn::colors::white);
    tag.add<NameTag>();
}
