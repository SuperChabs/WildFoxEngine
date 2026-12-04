#version 460 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoords;

layout(std140, binding = 1) uniform CameraBlock {
    mat4  view;
    mat4  projection;
    vec3  cameraPos;
    float nearZ;
};

out vec2 TexCoords;

uniform mat4 model;

void main()
{
    TexCoords = aTexCoords;
    gl_Position = projection * view * model * vec4(aPos, 0.0, 1.0);
}