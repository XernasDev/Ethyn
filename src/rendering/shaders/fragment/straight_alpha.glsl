// Drawing over a transparent background multiplies the colors by their opacity, unlike those of an image file.
void main()
{
    vec4 color = texture(baseTexture, uv);
    outColor = color.a > 0.0 ? vec4(color.rgb / color.a, color.a) : vec4(0.0);
}
