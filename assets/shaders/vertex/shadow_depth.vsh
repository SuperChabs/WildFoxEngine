#version 460 core

layout (location = 0) in vec3 aPos;

struct InstanceData{
    mat4 model;
    mat4 normal;
};

layout(std430, binding = 2) readonly buffer MatrixBlock {
    InstanceData data[];
};

uniform mat4 lightSpaceMatrix;

void main()
{
    gl_Position = lightSpaceMatrix * data[gl_BaseInstance + gl_InstanceID].model * vec4(aPos, 1.0);
}