#pragma once

#include <vector>

#include <raylib.h>

#include <ethyn/math/vector2.h>
#include <ethyn/math/vector3.h>
#include <ethyn/rendering/model.h>

namespace ethyn
{
    struct Geometry
    {
        std::vector<Vector3> positions;
        std::vector<Vector3> normals;
        std::vector<Vector2> uvs;
        std::vector<unsigned short> indices;
    };

    struct ModelAccess
    {
        static const ::Model& raylibModel(const Model& model);
        static Model fromMesh(const Mesh& mesh);
        static Model fromGeometry(const Geometry& geometry);
    };

    inline const ::Model& toRaylib(const Model& model) { return ModelAccess::raylibModel(model); }
}
