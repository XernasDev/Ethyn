void main()
{
    vec4 color = texture(baseTexture, uv) * baseColor;
    if (color.a == 0.0) discard;

    vec3 light = vec3(ambientLight);
    for (int i = 0; i < lightCount; ++i)
    {
        vec3 direction = normalize(lightPositions[i] - worldPosition);
        light += max(dot(normalize(normal), direction), 0.0) * lightColors[i];
    }
    outColor = vec4(color.rgb * min(light, 1.0), color.a);
}
