#pragma once

#include <string>
#include <utility>

#include <ethyn/ethyn.h>

#include "demo/shapes.h"

// The coins to collect in the world, and their counter on the HUD.

constexpr int coinCount = 5;

// A ring that closes as the coins are collected, around their number.
class CoinCounter : public ethyn::Module
{
public:
    explicit CoinCounter(int total) : total_(total) {}

    void onStart() override
    {
        number_ = actor().get<ethyn::Text>();
        number_->setContent("0");
    }

    void collect()
    {
        ++collected_;
        number_->setContent(std::to_string(collected_));

        if (ring_) ring_->destroy();
        ring_ = &actor().addChild("Coin ring");
        const float share = static_cast<float>(collected_) / static_cast<float>(total_);
        ring_->add<ethyn::RenderingModule>(ethyn::Model::ring(17.0f, 22.0f, 90.0f, 90.0f - 360.0f * share),
                                           ethyn::ColorMaterial(ethyn::colors::gold));
    }

private:
    int total_;
    int collected_ = 0;
    ethyn::Text* number_ = nullptr;
    ethyn::Actor* ring_ = nullptr;
};

class Coin : public ethyn::Module
{
public:
    Coin(int number, ethyn::Sound sound) : number_(number), sound_(std::move(sound)) {}

    void onContact(ethyn::Actor& other) override
    {
        if (!other.get<ethyn::Character>()) return;

        ethyn::Actor& icon = scene().find("Hud")->addChild("Coin icon");
        icon.transform.position = { 40.0f + 40.0f * static_cast<float>(number_), 40.0f, 1.0f };
        icon.add<ethyn::RenderingModule>(ethyn::Model::circle(14.0f), ethyn::ColorMaterial(ethyn::colors::gold));

        scene().find("Coin counter")->get<CoinCounter>()->collect();
        sound_.play({ .volume = 0.6f, .pitch = 2.0f });
        actor().destroy();
    }

private:
    int number_;
    ethyn::Sound sound_;
};

inline void addCoin(ethyn::Scene& scene, int number, ethyn::Vector3 position, const ethyn::Sound& sound)
{
    ethyn::Actor& coin = scene.add("Coin");
    coin.transform.position = position;
    coin.add<ethyn::RenderingModule>(ethyn::Model::sphere(0.25f), lit(ethyn::colors::gold));
    coin.add<ethyn::Trigger>(ethyn::Sphere{ 0.4f });
    coin.add<Coin>(number, sound);
}

inline void addCoins(ethyn::Scene& scene, const ethyn::Sound& sound)
{
    constexpr ethyn::Vector3 positions[coinCount] {
        {  0.0f, 0.8f, -3.0f },   // On the ground
        { -4.0f, 2.6f, -6.0f },   // Top of the slope
        {  3.0f, 2.3f, -6.0f },   // Top of the stairs
        {  8.0f, 4.0f, -5.0f },   // Above the lift
        { -5.0f, 4.0f,  4.0f },   // Above the jump pad
    };
    for (int i = 0; i < coinCount; ++i)
        addCoin(scene, i, positions[i], sound);
}

inline void addCoinPanel(ethyn::Actor& hud, ethyn::Color background)
{
    ethyn::Actor& panel = hud.addChild("Coin panel");
    panel.transform.position = { 120.0f, 40.0f, 0.0f };
    panel.add<ethyn::RenderingModule>(ethyn::Model::roundedRectangle(210.0f, 44.0f, 12.0f), ethyn::ColorMaterial(background));

    ethyn::Actor& counter = hud.addChild("Coin counter");
    counter.transform.position = { 260.0f, 40.0f, 1.0f };
    counter.add<ethyn::RenderingModule>(ethyn::Model::circle(22.0f), ethyn::ColorMaterial(background));
    counter.add<ethyn::Text>("", 20.0f, ethyn::colors::white);
    counter.add<CoinCounter>(coinCount);
}
