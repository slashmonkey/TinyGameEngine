// Diffuse irradiance convolution.
// For each direction N on the cube, integrate the incoming radiance
// over all directions in the hemisphere → average diffuse light colour.
#version 330 core
out vec4 FragColor;

in vec3 WorldPos;

uniform samplerCube environmentMap;

const float PI = 3.14159265359;

void main()
{
    // The direction we are computing irradiance for
    vec3 N = normalize(WorldPos);

    // Build an arbitrary TBN so we can iterate the hemisphere in tangent space
    vec3 up = vec3(0.0, 1.0, 0.0);
    vec3 right = normalize(cross(up, N));
    up = normalize(cross(N, right));

    vec3 irradiance = vec3(0.0);
    float sampleDelta = 0.025;   // ~6000 samples, enough for smooth results
    float nrSamples = 0.0;

    for (float phi = 0.0; phi < 2.0 * PI; phi += sampleDelta)
    {
        for (float theta = 0.0; theta < 0.5 * PI; theta += sampleDelta)
        {
            // Spherical → Cartesian in tangent space
            vec3 tangentSample = vec3(sin(theta) * cos(phi),
                                      sin(theta) * sin(phi),
                                      cos(theta));

            // Transform to world space
            vec3 sampleVec = tangentSample.x * right +
                             tangentSample.y * up    +
                             tangentSample.z * N;

            irradiance += texture(environmentMap, sampleVec).rgb
                          * cos(theta) * sin(theta);
            nrSamples++;
        }
    }

    irradiance = PI * irradiance * (1.0 / float(nrSamples));
    FragColor = vec4(irradiance, 1.0);
}
