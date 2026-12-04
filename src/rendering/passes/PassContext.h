#pragma once

#include <unordered_map>
#include <vector>

#include <glm/glm.hpp>
#include <entt/entt.hpp>
#include <glad/glad.h>

#include <rendering/core/UniformBufferObject.h>

#include "ECS/components/Light.h"
#include "ECS/components/Rendering.h"

struct ShadowOutputs {
    std::vector<glm::mat4> *lightMatrices = nullptr;

    GLuint dirSpotArray = 0;
    GLuint cubeArray = 0;

    float pointFarPlane = 100.0f;
};

struct ObjectData {
    c_Mesh       mesh{};
    c_Material   material{};

    glm::mat4    model{};

    c_Visibility visibility{};
};

struct LightData {
    c_Light lightData{};

    entt::entity entity = entt::null;

    int16_t shadowIndex = -1;
};

struct FrameContext {
    std::vector<ObjectData> *objectDatas = nullptr;
    std::vector<LightData>  *lightDatas = nullptr;

    ShadowOutputs shadows;

    glm::mat4 view{};
    glm::mat4 projection{};
    glm::vec3 cameraPos{};

    UniformBufferObject *gpuLightUBO = nullptr;
    UniformBufferObject *gpuCameraUBO = nullptr;

    GLuint targetFBO  = 0;
    GLuint sceneFBO   = 0;
    GLuint sceneColor = 0;

    int width  = 0;
    int height = 0;
};
