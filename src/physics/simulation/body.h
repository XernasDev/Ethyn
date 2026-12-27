#pragma once

#include <functional>

#include <ethyn/math/quaternion.h>
#include <ethyn/math/transform.h>
#include <ethyn/math/vector3.h>
#include <ethyn/physics/shape.h>

namespace ethyn
{
    class Actor;
}

namespace ethyn::physics
{
    class Body
    {
    public:
        virtual ~Body() = default;

        Body(const Body&) = delete;
        Body& operator=(const Body&) = delete;

        Vector3 position() const { return position_; }
        Quaternion rotation() const { return rotation_; }
        Transform transform() const { return { position_, rotation_, scale_ }; }

        void setPosition(Vector3 position) { position_ = position; }
        void setTransform(const Transform& transform);

        const Shape& shape() const { return shape_; }
        bool isTrigger() const { return trigger_; }

        Actor* actor   = nullptr;
        Actor* owner   = nullptr;   // Topmost parent of the actor, bodies of the same owner ignore each other
        bool   enabled = true;

        // Called by World::notifyContacts, when the contact starts and when it ends.
        std::function<void(Body& other)> onContact;
        std::function<void(Body& other)> onSeparate;

    protected:
        Body(const Shape& shape, Vector3 position, Quaternion rotation, bool trigger);

        virtual Transform shapeTransform() const { return transform(); }

    private:
        friend class Character;
        friend class World;

        Shape      shape_;
        Vector3    position_;
        Quaternion rotation_;
        Vector3    scale_ { 1.0f, 1.0f, 1.0f };
        bool       trigger_;
    };
}
