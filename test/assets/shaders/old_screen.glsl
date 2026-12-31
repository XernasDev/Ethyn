uniform float lineCount;

void main()
{
    vec2 fromCenter = uv * 2.0 - 1.0;
    vec2 curved = fromCenter * (1.0 + 0.06 * dot(fromCenter.yx, fromCenter.yx));

    float line   = 0.85 + 0.15 * sin(uv.y * lineCount * 6.2832);
    float inside = float(max(abs(curved.x), abs(curved.y)) < 1.0);

    vec3 color = texture(baseTexture, curved * 0.5 + 0.5).rgb;
    outColor = vec4(color * line * inside, 1.0);
}
