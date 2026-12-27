void main()
{
    outColor = texture(baseTexture, uv) * baseColor;
    if (outColor.a == 0.0) discard;
}
