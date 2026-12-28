/**
 * @file asRegisterPhysics.cpp
 * @brief Registration of physics functions for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asRegisterPhysics.h"

#include <glm/vec3.hpp>

#include <string>

#include "ASMakro.h"
#include "asScriptError.h"
#include "ECS/components/Physics.h"

namespace {
    void AddImpulse(ECSWorld *world, const entt::entity e, const glm::vec3 &impulse, const float maxVelocity) {
        const std::string entity = "entity " + std::to_string(static_cast<unsigned int>(e));

        if (!world->IsValid(e)) {
            asScriptError::Report("AddImpulse", entity + " is not valid");
            return;
        }

        if (!world->HasComponent<c_RigidBody>(e)) {
            asScriptError::Report("AddImpulse", entity + " has no RigidBody component");
            return;
        }

        auto &rb = world->GetComponent<c_RigidBody>(e);

        if (rb.m_invMass == 0.0f) {
            asScriptError::Report("AddImpulse", entity + " is static (mass = 0), impulse ignored");
            return;
        }

        rb.m_linearVelocity += impulse * rb.m_invMass;

        if (maxVelocity == 0.0f) return;

        if (rb.m_linearVelocity.x > maxVelocity) rb.m_linearVelocity.x = maxVelocity;
        if (rb.m_linearVelocity.z > maxVelocity) rb.m_linearVelocity.z = maxVelocity;

        if (rb.m_linearVelocity.x < -maxVelocity) rb.m_linearVelocity.x = -maxVelocity;
        if (rb.m_linearVelocity.z < -maxVelocity) rb.m_linearVelocity.z = -maxVelocity;
    }
}

void asRegisterPhysics::Register(asIScriptEngine *engine, ECSWorld *world) {
    const int r = engine->RegisterGlobalFunction(
        "void AddImpulse(uint64 self, const vec3 &in, const float velocity = 0.0f)",
        asFUNCTIONPR(AddImpulse, (ECSWorld *, entt::entity, const glm::vec3 &, float), void),
        asCALL_CDECL_OBJFIRST,
        world
    );
    AS_CHECK(r, "AddImpulse");
}
