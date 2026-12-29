#include <ethyn/physics/body.h>

#include <stdexcept>

#include <ethyn/ecs/scene.h>
#include <ethyn/physics/physics.h>

#include "physics/simulation/mobile_body.h"

namespace ethyn
{
    Body::Body(const Shape& shape, const BodySettings& settings)
        : shape_(shape), settings_(settings)
    {
        if (settings.mass < 0.0f)
            throw std::invalid_argument("ethyn::Body: the mass cannot be negative");
    }

    void Body::onStart()
    {
        if (settings_.mass == 0.0f)
        {
            body_ = &scene().physics().addBody(*this, actor(), shape_);
            return;
        }

        if (actor().parent())
            throw std::logic_error("ethyn::Body: with a mass, its actor cannot have a parent");

        mobile_ = &scene().physics().addMobileBody(*this, actor(), shape_, settings_);
        body_   = mobile_;
    }

    void Body::onStop()
    {
        if (body_) scene().physics().remove(*body_);
        body_   = nullptr;
        mobile_ = nullptr;
    }

    void Body::walk(Vector3 velocity) { mobile().walk(velocity); }
    void Body::jump(float height) { mobile().jump(height); }
    void Body::push(Vector3 impulse) { mobile().push(impulse); }
    void Body::setVelocity(Vector3 velocity) { mobile().setVelocity(velocity); }

    bool Body::isGrounded() const { return mobile_ && mobile_->isGrounded(); }
    Vector3 Body::velocity() const { return mobile_ ? mobile_->velocity() : Vector3{}; }

    physics::MobileBody& Body::mobile() const
    {
        if (settings_.mass == 0.0f)
            throw std::logic_error("ethyn::Body: give it a mass to move it");
        if (!mobile_)
            throw std::logic_error("ethyn::Body: use it once its actor has started");
        return *mobile_;
    }
}
