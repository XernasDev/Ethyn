uniform float time;
uniform float waveHeight;

void main()
{
    float angle    = vertexPosition.x * 5.0 - time * 6.0;
    float strength = waveHeight * vertexUv.x;   // The left side is held still
    float slope    = strength * 5.0 * cos(angle);

    placeVertex(vertexPosition + vertexNormal * strength * sin(angle), normalize(vec3(-slope, 1.0, 0.0)));
}
