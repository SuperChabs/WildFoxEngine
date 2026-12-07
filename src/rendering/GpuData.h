#pragma once

#include <cstdint>

#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>

constexpr uint8_t MAX_LIGHTS = 10;

constexpr uint8_t GPU_LIGHT_UBO_SLOT     = 0;
constexpr uint8_t GPU_CAMERA_UBO_SLOT    = 1;
constexpr uint8_t GPU_INSTANCE_SSBO_SLOT = 2;

constexpr uint8_t MAX_POINT_LIGHTS    = 4;
constexpr uint8_t MAX_DIR_SPOT_LIGHTS = 6;
constexpr uint8_t MAX_SHADOW_LIGHTS   = MAX_DIR_SPOT_LIGHTS + MAX_POINT_LIGHTS;

/**
 * @struct GpuInstanceData
 * @brief Data for SSBO of all instanced objects
 */
struct GpuInstanceData {
    glm::mat4 modelMatrix{};
    glm::mat4 normalMatrix{};
};
static_assert(sizeof(GpuInstanceData) == 2 * sizeof(glm::mat4));

/**
 * @struct GpuLight
 * @brief Wrapper between engine and gpu light.
 * First 3 digits of vec4 are pre underscored. Last digit is after underscored.
 */
struct GpuLight {
    glm::vec4 direction_constant;
    glm::vec4 ambient_linear;
    glm::vec4 diffuse_quadratic;
    glm::vec4 specular_farPlane;

    glm::vec3 position;
    int _pad{};

    glm::vec2  inner_outer_cutoff;
    glm::ivec2 shadowIndex_lightType;
};
static_assert(sizeof(GpuLight) % 16 == 0);

/**
 * @struct GpuDataLight
 * @brief Data for UBO of all lights and number of lights
 */
struct GpuDataLight {
    /// reserve array for maximum number of lights
    GpuLight lights[MAX_LIGHTS];

    /// actual number of lights
    int numLights = 0;

    /// some bullshit for padding
    glm::vec3 _pad{};
};
/// idk, some bullshit to prove size of GpuLightUBO
static_assert(sizeof(GpuDataLight) == sizeof(GpuLight) * MAX_LIGHTS + sizeof(int) + sizeof(glm::vec3));

/**
 * @struct GpuCamera
 * @brief Wrapper between engine and gpu camera.
 */
struct GpuCamera {
    /// cameras matrices
    glm::mat4 view;
    glm::mat4 projection;

    glm::vec3 cameraPos;
    float nearZ{};
};
static_assert(sizeof(GpuCamera) == sizeof(glm::mat4) * 2 + sizeof(glm::vec3) + sizeof(float));