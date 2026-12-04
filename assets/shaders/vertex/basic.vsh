#version 460 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;

layout(std140, binding = 1) uniform CameraBlock {
    mat4  view;
    mat4  projection;
    vec3  cameraPos;
    float nearZ;
};

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;
out vec4 FragPosLightSpace;

uniform mat4 model;
uniform mat4 lightSpaceMatrix;

void main()
{
    vec4 worldPos      = model * vec4(aPos, 1.0);
    FragPos            = worldPos.xyz;

    Normal             = mat3(transpose(inverse(model))) * aNormal;
    TexCoords          = aTexCoords;
    FragPosLightSpace  = lightSpaceMatrix * worldPos;

    gl_Position        = projection * view * worldPos;
}