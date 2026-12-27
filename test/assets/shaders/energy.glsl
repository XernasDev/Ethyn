uniform vec4 glowColor;
uniform float bandCount;
uniform float time;
uniform float charge;   // 0 when the player is far, 1 when they are close

vec3 receivedLight()
{
    vec3 light = vec3(ambientLight);
    for (int i = 0; i < lightCount; ++i)
    {
        vec3 direction = normalize(lightPositions[i] - worldPosition);
        light += max(dot(normalize(normal), direction), 0.0) * lightColors[i];
    }
    return min(light, 1.0);
}

void main()
{
    float bands = 0.5 + 0.5 * sin(normalize(normal).y * bandCount * 3.1416 - time * 4.0);
    float glow = bands * mix(0.15, 1.0, charge);

    outColor = vec4(mix(baseColor.rgb * receivedLight(), glowColor.rgb, glow), 1.0);
}
