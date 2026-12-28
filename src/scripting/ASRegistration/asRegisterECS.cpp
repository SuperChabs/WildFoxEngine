/**
 * @file asRegisterECS.cpp
 * @brief Registration of entities and component getters for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asRegisterECS.h"

#include <entt/entt.hpp>

#include <string>

#include "ASMakro.h"
#include "asScriptError.h"
#include "ECS/components/Camera.h"
#include "ECS/components/Metadata.h"
#include "ECS/components/Physics.h"
#include "ECS/components/Transform.h"
#include "ECS/components/UI.h"

namespace {
    std::string EntityName(const entt::entity e) {
        return "entity " + std::to_string(static_cast<unsigned int>(e));
    }

    template<typename T>
    T *GetComponentChecked(ECSWorld *world, const entt::entity e, const char *function, const char *component) {
        if (!world->IsValid(e)) {
            asScriptError::Report(function, EntityName(e) + " is not valid");
            return nullptr;
        }

        if (!world->HasComponent<T>(e)) {
            asScriptError::Report(function, EntityName(e) + " has no " + component + " component");
            return nullptr;
        }

        return &world->GetComponent<T>(e);
    }

    c_Transform *GetTransform(ECSWorld *world, const entt::entity e) {
        return GetComponentChecked<c_Transform>(world, e, "GetTransform", "Transform");
    }

    c_CameraOrientation *GetCameraOrientation(ECSWorld *world, const entt::entity e) {
        return GetComponentChecked<c_CameraOrientation>(world, e, "GetCameraOrientation", "CameraOrientation");
    }

    c_RigidBody *GetRigidBody(ECSWorld *world, const entt::entity e) {
        return GetComponentChecked<c_RigidBody>(world, e, "GetRigidBody", "RigidBody");
    }

    c_UIRect *GetUIRect(ECSWorld *world, const entt::entity e) {
        return GetComponentChecked<c_UIRect>(world, e, "GetUIRect", "UIRect");
    }

    c_UITransform *GetUITransform(ECSWorld *world, const entt::entity e) {
        return GetComponentChecked<c_UITransform>(world, e, "GetUITransform", "UITransform");
    }

    bool IsValid(ECSWorld *world, const entt::entity e) {
        return world->IsValid(e);
    }

    void DestroyEntity(ECSWorld *world, const entt::entity e) {
        if (!world->IsValid(e)) {
            asScriptError::Report("DestroyEntity", EntityName(e) + " is not valid");
            return;
        }

        world->DestroyEntity(e);
    }

    entt::entity GetEntityByName(ECSWorld *world, const std::string &name) {
        entt::entity result = entt::null;
        world->Each<c_Tag>([&](const entt::entity e, const c_Tag &tag) {
            if (tag.name == name)
                result = e;
        });

        if (result == entt::null)
            asScriptError::Report("GetEntityByName", "no entity named '" + name + "'");

        return result;
    }

    void CreateEntity(ECSWorld *world, const std::string &name) {
        world->CreateEntity(name);
    }
}

void asRegisterECS::Register(asIScriptEngine *engine, ECSWorld *world) {
    int r;

    r = engine->RegisterGlobalFunction(
        "void DestroyEntity(uint64 e)",
        asFUNCTIONPR(DestroyEntity, (ECSWorld *, entt::entity), void),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "DestroyEntity");

    r = engine->RegisterGlobalFunction(
        "Transform@ GetTransform(uint64 e)",
        asFUNCTIONPR(GetTransform, (ECSWorld *, entt::entity), c_Transform *),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "GetTransform");

    r = engine->RegisterGlobalFunction(
        "CameraOrientation@ GetCameraOrientation(uint64 e)",
        asFUNCTIONPR(GetCameraOrientation, (ECSWorld *, entt::entity), c_CameraOrientation *),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "GetCameraOrientation");

    r = engine->RegisterGlobalFunction(
        "RigidBody@ GetRigidBody(uint64 e)",
        asFUNCTIONPR(GetRigidBody, (ECSWorld *, entt::entity), c_RigidBody *),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "GetRigidBody");

    r = engine->RegisterGlobalFunction(
        "UIRect@ GetUIRect(uint64 e)",
        asFUNCTIONPR(GetUIRect, (ECSWorld *, entt::entity), c_UIRect *),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "GetUIRect");

    r = engine->RegisterGlobalFunction(
        "UITransform@ GetUITransform(uint64 e)",
        asFUNCTIONPR(GetUITransform, (ECSWorld *, entt::entity), c_UITransform *),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "GetUITransform");

    r = engine->RegisterGlobalFunction(
        "uint64 GetEntityByName(const string &in name)",
        asFUNCTIONPR(GetEntityByName, (ECSWorld *, const std::string &), entt::entity),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "GetEntityByName");

    r = engine->RegisterGlobalFunction(
        "bool IsValidEntity(uint64 e)",
        asFUNCTIONPR(IsValid, (ECSWorld *, entt::entity), bool),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "IsValidEntity");

    r = engine->RegisterGlobalFunction(
        "void CreateEntity(const string &in)",
        asFUNCTIONPR(CreateEntity, (ECSWorld *, const std::string &), void),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "CreateEntity");
}
