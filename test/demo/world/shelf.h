#pragma once

#include <cstddef>
#include <vector>

#include <ethyn/ethyn.h>

#include "demo/shapes.h"

// Four objects on a shelf, all drawn in a single image, test/assets/textures/items.png.

inline void addPicture(ethyn::Actor& shelf, const ethyn::Texture& picture, ethyn::Vector3 position)
{
    constexpr float pixelsPerUnit = 16.0f;
    const ethyn::Vector2 size = picture.size() * (1.0f / pixelsPerUnit);

    ethyn::Actor& actor = shelf.addChild("Picture");
    actor.transform.position = position;
    actor.add<ethyn::RenderingModule>(ethyn::Model::rectangle(size.x, size.y), ethyn::TextureMaterial(picture));
}

inline void addShelf(ethyn::Scene& scene)
{
    // The objects are 16x16 pixels, above a board as wide as the image.
    const ethyn::Texture image = ethyn::Texture::load(ETHYN_TEST_ASSETS "/textures/items.png").value();
    const ethyn::Texture board = image.crop({ 0.0f, 16.0f }, { 64.0f, 8.0f });
    const std::vector<ethyn::Texture> objects = image.crop({ 0.0f, 0.0f }, { 64.0f, 16.0f }).split({ 16.0f, 16.0f });

    ethyn::Actor& shelf = scene.add("Shelf");
    shelf.transform.position = { -8.5f, 1.0f, 1.0f };

    addPicture(shelf, board, { 0.0f, 0.0f, 0.0f });
    for (std::size_t i = 0; i < objects.size(); ++i)
        addPicture(shelf, objects[i], { static_cast<float>(i) - 1.5f, 0.75f, 0.0f });

    addSign(scene, "One image", { -8.5f, 2.7f, 1.0f });
}
