#pragma once

#include "physics/checks.h"

inline void testVectors()
{
    using ethyn::Vector2;

    checkNear(length(Vector3{ 2.0f, 3.0f, 6.0f }), 7.0f, 1e-5f, "length of a Vector3");
    checkNear(length(normalized(Vector3{ 2.0f, 3.0f, 6.0f })), 1.0f, 1e-5f, "a normalized Vector3 has a length of 1");
    checkNear(length(normalized(Vector3{})), 0.0f, 0.0f, "a zero Vector3 stays zero once normalized");

    const Vector3 up = cross(Vector3{ 0.0f, 0.0f, 1.0f }, Vector3{ 1.0f, 0.0f, 0.0f });
    checkNear(dot(up, Vector3{ 0.0f, 1.0f, 0.0f }), 1.0f, 1e-5f, "Z cross X is Y");

    checkNear(length(Vector2{ 4.0f, 6.0f } - Vector2{ 1.0f, 2.0f }), 5.0f, 1e-5f, "distance between two Vector2");
    checkNear(normalized(Vector2{ 3.0f, 4.0f }).y, 0.8f, 1e-5f, "a normalized Vector2 keeps its direction");
    checkNear(length(normalized(Vector2{})), 0.0f, 0.0f, "a zero Vector2 stays zero once normalized");
    checkNear(dot(Vector2{ 1.0f, 2.0f }, -Vector2{ 3.0f, 4.0f }), -11.0f, 1e-5f, "dot of two Vector2");
}
