#include "TransformSerializer.h"

#include <glm/glm.hpp>
#include <glm/gtx/euler_angles.hpp>

#include "ECS/components/Transform.h"

json TransformSerializer::Serialize(ECSWorld *world, entt::entity entity) {
    if (!world->HasComponent<c_Transform>(entity))
        return json::object();

    auto &t = world->GetComponent<c_Transform>(entity);

    glm::quat normRot = glm::normalize(t.rotation);
    glm::vec3 euler = glm::degrees(glm::eulerAngles(normRot));

    return json{
        {"position", {t.position.x, t.position.y, t.position.z}},
        {"rotation", {euler.x, euler.y, euler.z}},
        {"scale", {t.scale.x, t.scale.y, t.scale.z}}
    };
}

entt::entity TransformSerializer::Deserialize(DeserializeContext &dcx, entt::entity entity, const json &data) {
    if (!data.contains("position") || !data.contains("rotation"))
        return entt::null;

    glm::vec3 pos = {data["position"][0], data["position"][1], data["position"][2]};
    glm::vec3 eulerDeg(data["rotation"][0], data["rotation"][1], data["rotation"][2]);
    glm::quat rot = glm::quat(glm::radians(eulerDeg));
    glm::vec3 scl = data.contains("scale")
                        ? glm::vec3{data["scale"][0], data["scale"][1], data["scale"][2]}
                        : glm::vec3{1.0f};

    dcx.world->AddComponent<c_Transform>(entity, pos, rot, scl);

    return entity;
}

bool TransformSerializer::CanSerialize(ECSWorld *world, entt::entity entity) const {
    return world->HasComponent<c_Transform>(entity);
}