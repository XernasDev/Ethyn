#pragma once

#include <utility>

#include <ethyn/ethyn.h>

#include "demo/player/block_builder.h"
#include "demo/player/look_around.h"
#include "demo/player/name_tag.h"
#include "demo/shapes.h"

// The player: how they are controlled and what they look like.

class PlayerController : public ethyn::Module
{
public:
    explicit PlayerController(ethyn::Sound sound) : sound_(std::move(sound)) {}

    void onStart() override
    {
        body_ = actor().get<ethyn::Body>();
        lookAround_ = actor().get<LookAround>();
        nameTag_ = scene().find("Name tag")->get<NameTag>();
        spawn_ = actor().transform.position;
    }

    void onFixedUpdate(float) override
    {
        if (nameTag_->isEditing())
        {
            body_->walk({});
            return;
        }

        const ethyn::Vector2 stick = ethyn::Input::leftStick();
        ethyn::Vector3 direction { stick.x, 0.0f, stick.y };
        if (ethyn::Input::isPressing(ethyn::Key::W)) direction.z -= 1.0f;
        if (ethyn::Input::isPressing(ethyn::Key::S)) direction.z += 1.0f;
        if (ethyn::Input::isPressing(ethyn::Key::A)) direction.x -= 1.0f;
        if (ethyn::Input::isPressing(ethyn::Key::D)) direction.x += 1.0f;
        body_->walk(lookAround_->toWorld(direction) * speed);

        const bool jumping = ethyn::Input::hasPressed(ethyn::Key::Space) || ethyn::Input::hasPressed(ethyn::GamepadButton::A);
        if (jumping && body_->isGrounded())
        {
            body_->jump(jumpHeight);
            sound_.play({ .volume = 0.4f, .pitch = 1.3f });
        }

        const bool fellOff = actor().transform.position.y < -10.0f;
        if (!fellOff) return;
        actor().transform.position = spawn_;
        body_->setVelocity({});
    }

private:
    static constexpr float speed      = 5.0f;
    static constexpr float jumpHeight = 1.2f;

    ethyn::Sound sound_;
    ethyn::Body* body_ = nullptr;
    LookAround* lookAround_ = nullptr;
    NameTag* nameTag_ = nullptr;
    ethyn::Vector3 spawn_;
};

inline void addLook(ethyn::Actor& player)
{
    ethyn::Actor& look = player.addChild("Look");
    look.transform.scale = { 0.5f, 1.6f, 0.5f };
    look.add<ethyn::RenderingModule>(ethyn::Model::cube(1.0f), lit(ethyn::colors::red));
}

inline ethyn::Actor& addPlayer(ethyn::Scene& scene, const ethyn::Sound& sound)
{
    ethyn::Actor& player = scene.add("Player");
    player.transform.position = { 0.0f, 0.8f, 4.0f };
    player.add<ethyn::Body>(ethyn::Capsule{ 1.6f, 0.3f }, ethyn::BodySettings{ .mass = 70.0f, .stepHeight = 0.3f });
    player.add<PlayerController>(sound);
    player.add<BlockBuilder>(sound);

    addLook(player);
    addNameTag(player);
    return player;
}
