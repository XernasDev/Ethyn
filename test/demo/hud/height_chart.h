#pragma once

#include <algorithm>
#include <vector>

#include <ethyn/ethyn.h>

// Curve of the height of the player over the last seconds.
class HeightChart : public ethyn::Module
{
public:
    explicit HeightChart(ethyn::Vector2 size) : size_(size) {}

    void onStart() override
    {
        player_ = scene().find("Player");
        heights_.assign(sampleCount, 0.0f);
        curve_ = &actor().addChild("Height curve").add<ethyn::RenderingModule>(curveModel(), ethyn::ColorMaterial(ethyn::colors::skyBlue));
    }

    void onFixedUpdate(float) override
    {
        heights_.erase(heights_.begin());
        heights_.push_back(player_->transform.position.y);
    }

    void onUpdate(float) override { curve_->model = curveModel(); }

private:
    static constexpr int sampleCount = 180;
    static constexpr float highest = 6.0f;

    ethyn::Model curveModel() const
    {
        std::vector<ethyn::Vector2> points;
        for (int i = 0; i < sampleCount; ++i)
        {
            const float progress = static_cast<float>(i) / (sampleCount - 1);
            const float height   = std::clamp(heights_[i] / highest, 0.0f, 1.0f);
            points.push_back({ (progress - 0.5f) * size_.x, (height - 0.5f) * size_.y });
        }
        return ethyn::Model::polyline(points, 2.0f);
    }

    ethyn::Vector2 size_;
    std::vector<float> heights_;
    ethyn::Actor* player_ = nullptr;
    ethyn::RenderingModule* curve_ = nullptr;
};

inline void addHeightChart(ethyn::Actor& hud, ethyn::Color background)
{
    ethyn::Actor& chart = hud.addChild("Height chart");
    chart.transform.position = { 120.0f, 110.0f, 0.0f };
    chart.add<ethyn::RenderingModule>(ethyn::Model::roundedRectangle(210.0f, 72.0f, 12.0f), ethyn::ColorMaterial(background));
    chart.add<HeightChart>(ethyn::Vector2{ 190.0f, 52.0f });
}
