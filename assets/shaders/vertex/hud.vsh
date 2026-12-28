#version 460 core

uniform vec2 uPos;
uniform vec2 uSize;
uniform vec2 uScreen;

void main() {
    vec2 c = vec2(gl_VertexID & 1, gl_VertexID >> 1);
    vec2 pixel = uPos + c * uSize;
    vec2 ndc = pixel  * 2.0 - 1.0;
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
}