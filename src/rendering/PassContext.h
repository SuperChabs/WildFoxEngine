#pragma once

#include <vector>

#include <glm/glm.hpp>
#include <entt/entt.hpp>
#include <glad/glad.h>

#include "ECS/components/Icon.h"
#include "ECS/components/Light.h"
#include "ECS/components/Physics.h"
#include "ECS/components/Rendering.h"
#include "ECS/components/UI.h"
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

inline std::tuple<ShaderObj*, RenderParams, Material*, float, float, Mesh*>
MakeKey(const c_Mesh &mesh, const c_Material &mat) {
    ShaderObj *shader = nullptr;
    RenderParams params{};

    auto *material = mat.material.get();
    if (material != nullptr) {
        shader = material->GetShaderObj();
        params = material->GetParams();
    }

    return std::make_tuple(shader, params, material, mat.tiling.x, mat.tiling.y, mesh.mesh.get());
}

struct ObjectData {
    c_Mesh     mesh{};
    c_Material material{};

    glm::mat4  model{};

    bool operator<(const ObjectData &rhs) const {
        return MakeKey(mesh, material) < MakeKey(rhs.mesh, rhs.material);
    }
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
        return MakeKey(mesh, material) != MakeKey(rhs.mesh, rhs.material);
    }
};

struct uiElementData {
    glm::vec2 position{0.0f};
    glm::vec2 size{0.5f};

    c_UIRect      rect{};
};

struct RenderDebugSettings {
    bool enableWireframe          = false;
    bool enablePostProcess        = false;
    bool enableDebugPhysicsRender = false;
};

struct FrameContext {
    std::vector<ObjectData>    *objectDatas       = nullptr;
    std::vector<LightData>     *lightDatas        = nullptr;
    std::vector<IconData>      *iconDatas         = nullptr;
    std::vector<ColliderData>  *colliderDatas     = nullptr;
    std::vector<DrawGroup>     *drawGroups        = nullptr;
    std::vector<DrawGroup>     *transparentGroups = nullptr;
    std::vector<uiElementData> *uiElementDatas    = nullptr;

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
