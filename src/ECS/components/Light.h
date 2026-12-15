#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include "../../rendering/Light.h"
#include "Transform.h"

struct c_Light {
    LightType type = LightType::DIRECTIONAL;

    glm::vec3 position{0.0f, 5.0f, 0.0f};
    glm::vec3 direction{0.0f, -1.0f, 0.0f};

    glm::vec3 ambient{0.2f, 0.2f, 0.2f};
    glm::vec3 diffuse{0.8f, 0.8f, 0.8f};
    glm::vec3 specular{1.0f, 1.0f, 1.0f};

    float intensity = 1.0f;
    bool isActive = true;
    bool castShadows = true;

    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
    float radius = 50.0f;

    float innerCutoff = 12.5f;
    float outerCutoff = 17.5f;

    c_Light() = default;

    explicit c_Light(const LightType t) : type(t) {
        if (t == LightType::DIRECTIONAL) {
            direction = glm::vec3(0.0f, -1.0f, 0.0f);
            ambient = glm::vec3(0.05f);
            diffuse = glm::vec3(0.4f);
            specular = glm::vec3(0.5f);
        } else if (t == LightType::POINT) {
            ambient = glm::vec3(0.05f);
            diffuse = glm::vec3(0.8f);
            specular = glm::vec3(1.0f);
        } else if (t == LightType::SPOT) {
            ambient = glm::vec3(0.0f);
            diffuse = glm::vec3(1.0f);
            specular = glm::vec3(1.0f);
        }
    }

    void SyncWithTransform(const c_Transform &transform) {
        position = transform.position;

        const glm::mat4 rotMat = glm::mat4_cast(transform.rotation);

        const glm::vec4 dir = rotMat * glm::vec4(0.0f, -1.0f, 0.0f, 0.0f);
        direction = glm::normalize(glm::vec3(dir));
    }
};