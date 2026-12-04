#version 460 core
layout (location = 0) in vec3 aPos;

out vec3 TexCoords;

layout(std140, binding = 1) uniform CameraBlock {
    mat4  view;
    mat4  projection;
    vec3  cameraPos;
    float nearZ;
};

void main() 
{
    TexCoords = aPos;

    mat4 skyboxView = mat4(mat3(view));

    vec4 pos = projection * skyboxView * vec4(aPos, 1.0);
    gl_Position = pos.xyww;
}