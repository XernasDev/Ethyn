#include <ethyn/rendering/model.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <vector>

#include "math/math3d.h"
#include "rendering/constants.h"
#include "rendering/model_access.h"

namespace ethyn
{
    namespace
    {
        Vector2 pointOnCircle(float degrees, float radiusX, float radiusY)
        {
            const float angle = radians(degrees);
            return { std::cos(angle) * radiusX, std::sin(angle) * radiusY };
        }

        // Shape in the XY plane, a texture covers its bounding box.
        Model flatModel(const std::vector<Vector2>& points, std::vector<unsigned short> indices)
        {
            const auto [left, right] = std::minmax_element(points.begin(), points.end(), [](Vector2 a, Vector2 b) { return a.x < b.x; });
            const auto [bottom, top] = std::minmax_element(points.begin(), points.end(), [](Vector2 a, Vector2 b) { return a.y < b.y; });
            const float width  = std::max(right->x - left->x, 1e-6f);
            const float height = std::max(top->y - bottom->y, 1e-6f);

            Geometry geometry;
            geometry.indices = std::move(indices);
            for (const Vector2& point : points)
            {
                geometry.positions.push_back({ point.x, point.y, 0.0f });
                geometry.normals.push_back({ 0.0f, 0.0f, 1.0f });
                geometry.uvs.push_back({ (point.x - left->x) / width, (top->y - point.y) / height });
            }
            return ModelAccess::fromGeometry(geometry);
        }

        Model convexShape(const std::vector<Vector2>& outline)
        {
            std::vector<unsigned short> indices;
            for (std::size_t i = 2; i < outline.size(); ++i)
                for (const std::size_t corner : { std::size_t{ 0 }, i - 1, i })
                    indices.push_back(static_cast<unsigned short>(corner));
            return flatModel(outline, std::move(indices));
        }

        // Points come in pairs, one on each side of the band.
        Model bandShape(const std::vector<Vector2>& sides, bool closed)
        {
            const std::size_t pairCount = sides.size() / 2;
            const std::size_t segmentCount = closed ? pairCount : pairCount - 1;

            std::vector<unsigned short> indices;
            for (std::size_t i = 0; i < segmentCount; ++i)
            {
                const std::size_t current = i * 2;
                const std::size_t next = (i + 1) % pairCount * 2;
                for (const std::size_t corner : { current, current + 1, next + 1, current, next + 1, next })
                    indices.push_back(static_cast<unsigned short>(corner));
            }
            return flatModel(sides, std::move(indices));
        }

        Vector2 direction(Vector2 from, Vector2 to)
        {
            const Vector2 offset{ to.x - from.x, to.y - from.y };
            const float length = std::hypot(offset.x, offset.y);
            return length > 0.0f ? Vector2{ offset.x / length, offset.y / length } : Vector2{ 0.0f, 0.0f };
        }
    }

    Model Model::rectangle(float width, float height)
    {
        const float x = width * 0.5f;
        const float y = height * 0.5f;
        return convexShape({ { -x, -y }, { x, -y }, { x, y }, { -x, y } });
    }

    Model Model::rectangleOutline(float width, float height, float thickness)
    {
        const float x = (width - thickness) * 0.5f;
        const float y = (height - thickness) * 0.5f;
        return polyline({ { -x, -y }, { x, -y }, { x, y }, { -x, y } }, thickness, true);
    }

    Model Model::roundedRectangle(float width, float height, float radius)
    {
        radius = std::clamp(radius, 0.0f, std::min(width, height) * 0.5f);
        const float x = width * 0.5f - radius;
        const float y = height * 0.5f - radius;
        const Vector2 centers[] = { { x, y }, { -x, y }, { -x, -y }, { x, -y } };

        std::vector<Vector2> outline;
        for (int corner = 0; corner < 4; ++corner)
            for (int i = 0; i <= cornerSegments; ++i)
            {
                const float degrees = 90.0f * (static_cast<float>(corner) + static_cast<float>(i) / cornerSegments);
                const Vector2 offset = pointOnCircle(degrees, radius, radius);
                outline.push_back({ centers[corner].x + offset.x, centers[corner].y + offset.y });
            }
        return convexShape(outline);
    }

    Model Model::circle(float radius)
    {
        return ellipse(radius * 2.0f, radius * 2.0f);
    }

    Model Model::ellipse(float width, float height)
    {
        std::vector<Vector2> outline;
        for (int i = 0; i < circleSegments; ++i)
            outline.push_back(pointOnCircle(360.0f * static_cast<float>(i) / circleSegments, width * 0.5f, height * 0.5f));
        return convexShape(outline);
    }

    Model Model::ring(float innerRadius, float outerRadius, float startAngle, float endAngle)
    {
        std::vector<Vector2> sides;
        for (int i = 0; i <= circleSegments; ++i)
        {
            const float degrees = startAngle + (endAngle - startAngle) * static_cast<float>(i) / circleSegments;
            sides.push_back(pointOnCircle(degrees, innerRadius, innerRadius));
            sides.push_back(pointOnCircle(degrees, outerRadius, outerRadius));
        }
        return bandShape(sides, false);
    }

    Model Model::polygon(const std::vector<Vector2>& points)
    {
        if (points.size() < 3)
            throw std::invalid_argument("ethyn::Model: a polygon needs at least 3 points");

        return convexShape(points);
    }

    Model Model::polyline(const std::vector<Vector2>& points, float thickness, bool closed)
    {
        if (points.size() < 2)
            throw std::invalid_argument("ethyn::Model: a polyline needs at least 2 points");

        const std::size_t count = points.size();
        std::vector<Vector2> sides;
        for (std::size_t i = 0; i < count; ++i)
        {
            const bool isFirst = i == 0 && !closed;
            const bool isLast  = i == count - 1 && !closed;
            const Vector2 after  = direction(points[isLast ? i - 1 : i], points[isLast ? i : (i + 1) % count]);
            const Vector2 before = isFirst ? after : direction(points[(i + count - 1) % count], points[i]);

            // The corner lies on the bisector of both segments, farther as the angle gets sharper.
            Vector2 bisector = direction({ 0.0f, 0.0f }, { -before.y - after.y, before.x + after.x });
            if (bisector.x == 0.0f && bisector.y == 0.0f) bisector = { -after.y, after.x };
            const float cosine = bisector.x * -after.y + bisector.y * after.x;
            const float reach  = thickness * 0.5f * std::min(longestMiter, 1.0f / std::max(cosine, 1e-6f));

            sides.push_back({ points[i].x + bisector.x * reach, points[i].y + bisector.y * reach });
            sides.push_back({ points[i].x - bisector.x * reach, points[i].y - bisector.y * reach });
        }
        return bandShape(sides, closed);
    }
}
