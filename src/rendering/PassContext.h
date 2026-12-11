#pragma once

#include <vector>

#include <glm/glm.hpp>
#include <entt/entt.hpp>
#include <glad/glad.h>

#include "ECS/components/Icon.h"
#include "ECS/components/Light.h"
#include "ECS/components/Physics.h"
#include "ECS/components/Rendering.h"
#include "rendering/core/UniformBufferObject.h"

struct ShadowOutputs {
    std::vector<glm::mat4> *lightMatrices = nullptr;

    GLuint dirSpotArray = 0;
    GLuint cubeArray = 0;

    float pointFarPlane = 100.0f;
};

struct IconData {
    c_Icon      icon{};
    c_Transform transform{};
};

struct ColliderData {
    c_Collider  collider{};
    c_Transform transform{};
};

struct ObjectData {
    c_Mesh       mesh{};
    c_Material   material{};

    glm::mat4    model{};
};

struct LightData {
    c_Light lightData{};

    entt::entity entity = entt::null;

    int16_t shadowIndex = -1;
};

struct DrawGroup {
    c_Mesh       mesh{};
    c_Material   material{};

    uint32_t base  = 0;
    uint32_t count = 0;

    /**
     * @brief Compares if ObjectData has the same datas as DrawGroup
     * @param rhs
     */
    bool operator!=(const ObjectData &rhs) const {
        return std::tie(this->mesh.mesh, this->material.material, this->material.tiling.x, this->material.tiling.y) !=
               std::tie(rhs.mesh.mesh,   rhs.material.material,   rhs.material.tiling.x,   rhs.material.tiling.y);
    }
};

struct RenderDebugSettings {
    bool enableWireframe          = false;
    bool enablePostProcess        = false;
    bool enableDebugPhysicsRender = false;
};

struct FrameContext {
    std::vector<ObjectData>   *objectDatas   = nullptr;
    std::vector<LightData>    *lightDatas    = nullptr;
    std::vector<IconData>     *iconDatas     = nullptr;
    std::vector<ColliderData> *colliderDatas = nullptr;
    std::vector<DrawGroup>    *drawGroups    = nullptr;

    ShadowOutputs shadows;

    glm::mat4 view{};
    glm::mat4 projection{};
    glm::vec3 cameraPos{};

    UniformBufferObject *gpuLightUBO  = nullptr;
    UniformBufferObject *gpuCameraUBO = nullptr;

    RenderDebugSettings *settings = nullptr;

    GLuint targetFBO  = 0;
    GLuint sceneFBO   = 0;
    GLuint sceneColor = 0;

    int width  = 0;
    int height = 0;
};
