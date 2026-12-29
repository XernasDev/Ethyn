#include "physics/simulation/body.h"

#include "math/math3d.h"

namespace ethyn::physics
{
    Body::Body(const Shape& shape, Vector3 position, Quaternion rotation, bool trigger)
        : shape_(shape),
          position_(position),
          rotation_(normalized(rotation)),
          previousPosition_(position_),
          previousRotation_(rotation_),
          trigger_(trigger)
    {
    }

    void Body::setTransform(const Transform& transform)
    {
        position_ = transform.position;
        rotation_ = normalized(transform.rotation);
        scale_    = transform.scale;
    }

    void Body::teleport(const Transform& transform)
    {
        setTransform(transform);
        previousPosition_ = position_;
        previousRotation_ = rotation_;
    }

    Vector3 Body::displacementAt(Vector3 point) const
    {
        const Vector3 arm = point - previousPosition_;
        const Quaternion turn = rotation_ * conjugate(previousRotation_);
        return position_ + rotate(arm, turn) - point;
    }
}
