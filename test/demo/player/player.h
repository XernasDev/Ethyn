#pragma once

#include <utility>

#include <ethyn/ethyn.h>

#include "demo/player/block_builder.h"
#include "demo/shapes.h"

// The character: how it is controlled and what it looks like.

class PlayerController : public ethyn::Module
{
public:
    explicit PlayerController(ethyn::Sound sound) : sound_(std::move(sound)) {}

    void onStart() override
    {
        character_ = actor().get<ethyn::Character>();
        spawn_ = actor().transform.position;
    }

    void onFixedUpdate(float) override
    {
        ethyn::Vector3 direction;
        if (ethyn::Input::isPressing(ethyn::Key::W)) direction.z -= 1.0f;
        if (ethyn::Input::isPressing(ethyn::Key::S)) direction.z += 1.0f;
        if (ethyn::Input::isPressing(ethyn::Key::A)) direction.x -= 1.0f;
        if (ethyn::Input::isPressing(ethyn::Key::D)) direction.x += 1.0f;
        character_->walk(direction * speed);

        if (ethyn::Input::hasPressed(ethyn::Key::Space) && character_->isGrounded())
        {
            character_->jump();
            sound_.play({ .volume = 0.4f, .pitch = 1.3f });
        }

        const bool fellOff = actor().transform.position.y < -10.0f;
        if (fellOff) actor().transform.position = spawn_;
    }

private:
    static constexpr float speed = 5.0f;

    ethyn::Sound sound_;
    ethyn::Character* character_ = nullptr;
    ethyn::Vector3 spawn_;
};

// The position of a character is at its feet, a cube is centered.
inline void addLook(ethyn::Actor& player)
{
    ethyn::Actor& look = player.addChild("Look");
    look.transform.position.y = 0.8f;
    look.transform.scale      = { 0.5f, 1.6f, 0.5f };
    look.add<ethyn::RenderingModule>(ethyn::Model::cube(1.0f), lit(ethyn::colors::red));
}

inline ethyn::Actor& addPlayer(ethyn::Scene& scene, const ethyn::Sound& sound)
{
    ethyn::Actor& player = scene.add("Player");
    player.transform.position = { 0.0f, 0.0f, 4.0f };
    player.add<ethyn::Character>(ethyn::CharacterSettings{ .height = 1.6f, .jumpHeight = 1.2f });
    player.add<PlayerController>(sound);
    player.add<BlockBuilder>(sound);

    addLook(player);
    return player;
}
