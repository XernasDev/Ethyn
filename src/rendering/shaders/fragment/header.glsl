#version 330

in vec3 worldPosition;
in vec3 normal;
in vec2 uv;

uniform vec4 baseColor;
uniform sampler2D baseTexture;

uniform float ambientLight;
uniform int lightCount;
uniform vec3 lightPositions[16];
uniform vec3 lightColors[16];

out vec4 outColor;

#line 1
