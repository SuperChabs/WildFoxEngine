#pragma once

#include <angelscript.h>
#include <glm/vec3.hpp>

#include "ASMakro.h"
#include "ECS/World.h"
#include "ECS/components/Physics.h"
#include "core/logging/Logger.h"

inline void AddImpulse(ECSWorld *world, const entt::entity e, const glm::vec3 &impulse) {
    if (!world) return;

    if (!world->HasComponent<c_RigidBody>(e)) return;

    auto &rb = world->GetComponent<c_RigidBody>(e);

    if (rb.m_invMass == 0.0f) return;

    rb.m_linearVelocity += impulse * rb.m_invMass;
}

inline void RegisterPhysics(asIScriptEngine *engine, ECSWorld *world) {
    int r;

    r = engine->RegisterGlobalFunction(
        "void AddImpulse(uint64 self, const vec3 &in)",
        asFUNCTIONPR(AddImpulse, (ECSWorld *, entt::entity, const glm::vec3 &), void),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "AddImpulse");
}