/**
 * @file UISerializer.cpp
 * @brief
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "UISerializer.h"

#include "ECS/components/UI.h"

namespace {
    glm::vec4 Vec4FromJson(const json &value) {
        if (!value.is_array() || value.size() < 4)
            return glm::vec4(0.0f);

        return {value[0].get<float>(), value[1].get<float>(), value[2].get<float>(), value[3].get<float>()};
    }

    glm::vec2 Vec2FromJson(const json &value) {
        if (!value.is_array() || value.size() < 2)
            return glm::vec2(0.0f);

        return {value[0].get<float>(), value[1].get<float>()};
    }
}

json UISerializer::Serialize(ECSWorld *world, const entt::entity entity) {
    if (!world->HasComponent<c_UIRect>(entity))
        return json::object();

    const auto &[color, position, size] = world->GetComponent<c_UIRect>(entity);
    return json{
        {"color", {color.x, color.y, color.z, color.w }},
        {"position", {position.x, position.y}},
        {"size", {size.x, size.y}}
    };
}

entt::entity UISerializer::Deserialize(DeserializeContext &dcx, const entt::entity entity, const json &data) {
    c_UIRect ui{
        .color    = Vec4FromJson(data.value("color", json::array({0.0f, 0.0f, 0.0f, 1.0f}))),
        .position = Vec2FromJson(data.value("position", json::array({0.5f, 0.5f}))),
        .size     = Vec2FromJson(data.value("size", json::array({0.5f, 0.5f})))
    };

    dcx.world->AddComponent<c_UIRect>(entity, ui);

    return entity;
}

bool UISerializer::CanSerialize(ECSWorld *world, entt::entity entity) const {
    return world->HasComponent<c_UIRect>(entity);
}
