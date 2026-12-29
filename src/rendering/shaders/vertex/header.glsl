#version 330

// Attribute locations are the ones raylib uploads its meshes with.
layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec2 vertexUv;
layout(location = 2) in vec3 vertexNormal;

uniform mat4 modelViewProjection;
uniform mat4 model;
uniform mat4 normalMatrix;
uniform vec2 textureRepeat;

out vec3 worldPosition;
out vec3 normal;
out vec2 uv;

void placeVertex(vec3 localPosition, vec3 localNormal)
{
    worldPosition = vec3(model * vec4(localPosition, 1.0));
    normal = mat3(normalMatrix) * localNormal;
    uv = vertexUv * textureRepeat;
    gl_Position = modelViewProjection * vec4(localPosition, 1.0);
}

#line 1
