#version 460 core

layout(location = 0) in vec3 aPos;

layout(std140, binding = 1) uniform CameraBlock {
    mat4  view;
    mat4  projection;
    vec3  cameraPos;
    float nearZ;
};

uniform float pointSize;

void main() {
    gl_Position = projection * view * vec4(aPos, 1.0);
    gl_PointSize = pointSize;
}