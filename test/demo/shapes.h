#pragma once

#include <string>

#include <ethyn/ethyn.h>

// Shortcuts shared by the other files of the demo.

inline ethyn::ColorMaterial lit(ethyn::Color color)
{
    return ethyn::ColorMaterial(color, ethyn::Shader::lit());
}

// A solid box, tilted by a slope in degrees.
inline ethyn::Actor& addBlock(ethyn::Scene& scene, const std::string& name, ethyn::Vector3 position, ethyn::Vector3 size,
                              ethyn::Color color, float slope = 0.0f)
{
    ethyn::Actor& block = scene.add(name);
    block.transform.position = position;
    block.transform.rotation = ethyn::Quaternion::fromEuler(slope, 0.0f, 0.0f);
    block.transform.scale    = size;

    block.add<ethyn::RenderingModule>(ethyn::Model::cube(1.0f), lit(color));
    block.add<ethyn::Body>(ethyn::Box{});
    return block;
}

inline void addSign(ethyn::Scene& scene, const std::string& content, ethyn::Vector3 position)
{
    ethyn::Actor& sign = scene.add("Sign");
    sign.transform.position = position;
    sign.add<ethyn::Text>(content, 0.6f, ethyn::colors::white);
}
