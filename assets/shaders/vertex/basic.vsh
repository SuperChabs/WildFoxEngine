#version 460 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;
layout(location = 3) in vec3 aTangent;
layout(location = 4) in vec3 aBitangent;

struct InstanceData {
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
out mat3 TBN;

void main()
{
    int idx = gl_BaseInstance + gl_InstanceID;
    mat4 model  = data[idx].model;
    mat3 normalMat = mat3(data[idx].normal);

    vec4 worldPos = model * vec4(aPos, 1.0);
    FragPos   = worldPos.xyz;
    TexCoords = aTexCoords;

    // compute normal
    vec3 N = normalize(normalMat * aNormal);
    Normal = N;

    // compute tangent
    vec3 T = normalize(mat3(model) * aTangent);
    T = normalize(T - dot(T, N) * N);

    // compute bitangent
    vec3 B = cross(N, T);
    // vec3 assimpB = mat3(model) * aBitangent;
    // if (dot(B, assimpB) < 0.0)
    //     B = -B;

    TBN = mat3(T, B, N);

    gl_Position = projection * view * worldPos;
}