#include "physics/simulation/body.h"

#include "math/math3d.h"

namespace ethyn::physics
{
    Body::Body(const Shape& shape, Vector3 position, Quaternion rotation, bool trigger)
        : shape_(shape), position_(position), rotation_(normalized(rotation)), trigger_(trigger)
    {
    }

    void Body::setTransform(const Transform& transform)
    {
        position_ = transform.position;
        rotation_ = normalized(transform.rotation);
        scale_    = transform.scale;
    }
}
