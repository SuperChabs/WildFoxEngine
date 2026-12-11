#version 460 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;

struct InstanceData{
    mat4 model;
    mat4 normal;
};

layout(std140, binding = 1) uniform CameraBlock {
    mat4  view;
    mat4  projection;
    vec3  cameraPos;
    float nearZ;
};

layout(std430, binding = 2) readonly buffer MatrixBlock {
    InstanceData data[];
};

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;
out vec4 FragPosLightSpace;

uniform mat4 lightSpaceMatrix;

void main()
{
    vec4 worldPos      = data[gl_BaseInstance + gl_InstanceID].model * vec4(aPos, 1.0);
    FragPos            = worldPos.xyz;

    Normal             = mat3(data[gl_BaseInstance + gl_InstanceID].normal) * aNormal;
    TexCoords          = aTexCoords;
    FragPosLightSpace  = lightSpaceMatrix * worldPos;

    gl_Position        = projection * view * worldPos;
}