#version 330 core
layout (location = 0) in vec3 IPos;
layout (location = 1) in vec2 ITexCoord;
layout (location = 2) in int  IMId;
layout (location = 3) in vec3 INormal;

out vec2 TexCoord;
out vec3 Normal;
flat out int MId;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(IPos, 1.0);
    TexCoord = ITexCoord;
    Normal = mat3(transpose(inverse(model))) * INormal;
    MId = IMId;
}
