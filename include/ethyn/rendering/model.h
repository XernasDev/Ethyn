#pragma once

#include <expected>
#include <memory>
#include <string>
#include <vector>

#include <ethyn/core/error.h>
#include <ethyn/math/vector2.h>

namespace ethyn
{
    // Lightweight handle, like Texture. Shapes are centered on their actor.
    class Model
    {
    public:
        static std::expected<Model, Error> load(const std::string& path);   // glTF or OBJ

        static Model rectangle(float width, float height);
        static Model rectangleOutline(float width, float height, float thickness);
        static Model roundedRectangle(float width, float height, float radius);
        static Model circle(float radius);
        static Model ellipse(float width, float height);
        static Model ring(float innerRadius, float outerRadius, float startAngle = 0.0f, float endAngle = 360.0f);   // Degrees, counterclockwise from the right
        static Model polygon(const std::vector<Vector2>& points);   // Convex
        static Model polyline(const std::vector<Vector2>& points, float thickness, bool closed = false);

        static Model plane(float width, float depth, int subdivisions = 1);   // Up to 255 subdivisions, for a vertex shader to bend
        static Model cube(float size);
        static Model sphere(float radius);

    private:
        Model() = default;

        friend struct ModelAccess;
        struct Data;

        std::shared_ptr<const Data> data_;
    };
}
