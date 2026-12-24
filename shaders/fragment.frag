#version 330 core

out vec4 FragColor;

flat in int MId;
in vec2 TexCoord;
in vec3 Normal;

uniform sampler2DArray texture1;

float rate = 0.15;
void main()
{
    vec3 N = normalize(Normal);
    vec3 L = normalize(vec3(1.0, 1.0, 2.0));

    float diffuse = max(dot(N, L), 0.0);

    vec3 albedo = texture(texture1, vec3(TexCoord, float(MId))).rgb;

    FragColor = vec4(
        albedo * (rate + (1 - rate) * diffuse),
        1.0
    );
}
