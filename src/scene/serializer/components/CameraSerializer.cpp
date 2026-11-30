#include <scene/serializer/components/CameraSerializer.h>

#include "ECS/components/Camera.h"

json CameraSerializer::Serialize(ECSWorld *world, entt::entity entity) {
    if (!world->HasComponent<c_Camera>(entity))
        return json::object();

    auto &cam = world->GetComponent<c_Camera>(entity);
    json camData{
        {"fov", cam.fov},
        {"nearPlane", cam.nearPlane},
        {"farPlane", cam.farPlane},
        {"movementSpeed", cam.movementSpeed},
        {"mouseSensitivity", cam.mouseSensitivity},
        {"isMainCamera", cam.isMainCamera},
        {"isActive", cam.isActive}
    };

    if (world->HasComponent<c_CameraOrientation>(entity)) {
        auto &orient = world->GetComponent<c_CameraOrientation>(entity);
        camData["orientation"] = {
            {"yaw", orient.yaw},
            {"pitch", orient.pitch}
        };
    }

    return camData;
}

entt::entity CameraSerializer::Deserialize(DeserializeContext &dcx, entt::entity entity, const json &data) {
    auto &camComp = dcx.world->AddComponent<c_Camera>(entity);
    camComp.fov = data.value("fov", 55.0f);
    camComp.nearPlane = data.value("nearPlane", 0.1f);
    camComp.farPlane = data.value("farPlane", 1000.0f);
    camComp.movementSpeed = data.value("movementSpeed", 3.5f);
    camComp.mouseSensitivity = data.value("mouseSensitivity", 0.1f);
    camComp.isMainCamera = data.value("isMainCamera", false);
    camComp.isActive = data.value("isActive", true);

    if (data.contains("orientation")) {
        auto &orient = data["orientation"];
        auto &orientComp = dcx.world->AddComponent<c_CameraOrientation>(entity);
        orientComp.yaw = orient.value("yaw", -95.0f);
        orientComp.pitch = orient.value("pitch", 0.0f);
    }

    return entity;
}

bool CameraSerializer::CanSerialize(ECSWorld *world, entt::entity entity) const {
    return world->HasComponent<c_Camera>(entity);
}