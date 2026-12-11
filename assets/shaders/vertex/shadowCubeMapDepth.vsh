#version 460 core

layout (location = 0) in vec3 aPos;

struct InstanceData{
    mat4 model;
    mat4 normal;
};

layout(std430, binding = 2) readonly buffer MatrixBlock {
    InstanceData data[];
};

void main()
{
    gl_Position = data[gl_BaseInstance + gl_InstanceID].model * vec4(aPos, 1.0);
}