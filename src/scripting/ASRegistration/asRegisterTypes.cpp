/**
 * @file asRegisterTypes.cpp
 * @brief Registration of vec2/vec3/vec4 and component types for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asRegisterTypes.h"

#include <glm/glm.hpp>

#include <new>
#include <string>

#include "ASMakro.h"
#include "ECS/components/Camera.h"
#include "ECS/components/Metadata.h"
#include "ECS/components/Physics.h"
#include "ECS/components/Rendering.h"
#include "ECS/components/Transform.h"

namespace {
    // vec4 operators
    glm::vec4 Vec4Add(const glm::vec4 &other, const glm::vec4 &self)  { return self + other; }
    glm::vec4 Vec4Sub(const glm::vec4 &other, const glm::vec4 &self)  { return self - other; }
    glm::vec4 Vec4MulF(const float scalar, const glm::vec4 &self)     { return self * scalar; }
    glm::vec4 Vec4MulV(const glm::vec4 &other, const glm::vec4 &self) { return self * other; }
    glm::vec4 Vec4MulAssign(const float scalar, glm::vec4 &self)      { return self *= scalar; }
    glm::vec4 Vec4Div(const glm::vec4 &other, const glm::vec4 &self)  { return self / other; }
    bool Vec4Equal(const glm::vec4 &other, const glm::vec4 &self) { return self == other; }
    void Vec4Constructor(glm::vec4 *self) { new(self) glm::vec4(0.0f); }
    void Vec4ConstructorXYZW(float x, float y, float z, float w, glm::vec4 *self) { new(self) glm::vec4(x, y, z, w); }

    // vec3 operators
    glm::vec3 Vec3Add(const glm::vec3 &other, const glm::vec3 &self)  { return self + other;   }
    glm::vec3 Vec3Sub(const glm::vec3 &other, const glm::vec3 &self)  { return self - other;   }
    glm::vec3 Vec3MulF(const float scalar, const glm::vec3 &self)     { return self * scalar;  }
    glm::vec3 Vec3MulV(const glm::vec3 &other, const glm::vec3 &self) { return self * other;   }
    glm::vec3 Vec3MulAssign(const float scalar, glm::vec3 &self)      { return self *= scalar; }
    glm::vec3 Vec3Div(const glm::vec3 &other, const glm::vec3 &self)  { return self / other;   }
    bool Vec3Equal(const glm::vec3 &other, const glm::vec3 &self) { return self == other; }
    void Vec3Constructor(glm::vec3 *self) { new(self) glm::vec3(0.0f); }
    void Vec3ConstructorXYZ(float x, float y, float z, glm::vec3 *self) { new(self) glm::vec3(x, y, z); }

    // vec2 operators
    glm::vec2 Vec2Add(const glm::vec2 &other, const glm::vec2 &self)  { return self + other; }
    glm::vec2 Vec2Sub(const glm::vec2 &other, const glm::vec2 &self)  { return self - other; }
    glm::vec2 Vec2MulF(const float scalar, const glm::vec2 &self)     { return self * scalar; }
    glm::vec2 Vec2MulV(const glm::vec2 &other, const glm::vec2 &self) { return self * other; }
    glm::vec2 Vec2MulAssign(const float scalar, glm::vec2 &self)      { return self *= scalar; }
    glm::vec2 Vec2Div(const glm::vec2 &other, const glm::vec2 &self)  { return self / other; }
    bool Vec2Equal(const glm::vec2 &other, const glm::vec2 &self) { return self == other; }
    void Vec2Constructor(glm::vec2 *self) { new(self) glm::vec2(0.0f); }
    void Vec2ConstructorXY(float x, float y, glm::vec2 *self) { new(self) glm::vec2(x, y); }

    glm::vec3 TransformGetRotation(const c_Transform *t) {
        const auto fromHint = glm::quat(glm::radians(t->eulerHint));
        if (std::abs(glm::dot(fromHint, t->rotation)) > 0.9999f)
            return t->eulerHint;
        return t->GetEulerDegrees();
    }

    void TransformSetRotation(const glm::vec3 &deg, c_Transform *t) {
        t->eulerHint = deg;
        t->rotation  = glm::quat(glm::radians(deg));
    }

    float RigidBodyGetInvMass(const c_RigidBody *r) {
        return r->m_invMass;
    }

    void RegisterVec4(asIScriptEngine *engine) {
        int r;

        r = engine->RegisterObjectType("vec4", sizeof(glm::vec4),
            asOBJ_VALUE | asGetTypeTraits<glm::vec4>() | asOBJ_APP_CLASS_ALLFLOATS | asOBJ_POD);
        AS_CHECK(r, "vec4 type");

        // -----------------------------------------------------------------------------------------------------------------
        // Behaviors
        // -----------------------------------------------------------------------------------------------------------------

        r = engine->RegisterObjectBehaviour(
            "vec4",
            asBEHAVE_CONSTRUCT,
            "void f()",
            asFUNCTION(Vec4Constructor),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec4 constructor");

        r = engine->RegisterObjectBehaviour(
            "vec4",
            asBEHAVE_CONSTRUCT,
            "void f(float, float, float, float)",
            asFUNCTION(Vec4ConstructorXYZW),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec4 constructor xyz");

        // -----------------------------------------------------------------------------------------------------------------
        // Properties
        // -----------------------------------------------------------------------------------------------------------------

        r = engine->RegisterObjectProperty(
            "vec4",
            "float x",
            asOFFSET(glm::vec4, x)
        );
        AS_CHECK(r, "vec4.x");

        r = engine->RegisterObjectProperty(
            "vec4",
            "float y",
            asOFFSET(glm::vec4, y)
        );
        AS_CHECK(r, "vec4.y");

        r = engine->RegisterObjectProperty(
            "vec4",
            "float z",
            asOFFSET(glm::vec4, z)
        );
        AS_CHECK(r, "vec4.z");

        r = engine->RegisterObjectProperty(
            "vec4",
            "float w",
            asOFFSET(glm::vec4, w)
        );
        AS_CHECK(r, "vec4.w");

        // -----------------------------------------------------------------------------------------------------------------
        // Methods
        // -----------------------------------------------------------------------------------------------------------------

        r = engine->RegisterObjectMethod(
            "vec4",
            "vec4 opAdd(const vec4 &in) const",
            asFUNCTION(Vec4Add),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec4 add");

        r = engine->RegisterObjectMethod(
            "vec4",
            "vec4 opSub(const vec4 &in) const",
            asFUNCTION(Vec4Sub),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec4 sub");

        r = engine->RegisterObjectMethod(
            "vec4",
            "vec4 opMul(float) const",
            asFUNCTION(Vec4MulF),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec4 mul");

        r = engine->RegisterObjectMethod(
            "vec4",
            "vec4 opMul_r(float) const",
            asFUNCTION(Vec4MulF),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec4 mul");

        r = engine->RegisterObjectMethod(
            "vec4",
            "vec4 opMul(const vec4 &in) const",
            asFUNCTION(Vec4MulV),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec4 mul");

        r = engine->RegisterObjectMethod(
            "vec4",
            "vec4 opMulAssign(float)",
            asFUNCTION(Vec4MulAssign),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec4 mulAssign");

        r = engine->RegisterObjectMethod(
            "vec4",
            "vec4 opDiv(const vec4 &in) const",
            asFUNCTION(Vec4Div),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec4 div");
    }

    void RegisterVec3(asIScriptEngine *engine) {
        int r;

        r = engine->RegisterObjectType(
            "vec3",
            sizeof(glm::vec3),
            asOBJ_VALUE | asGetTypeTraits<glm::vec3>() | asOBJ_APP_CLASS_ALLFLOATS | asOBJ_POD
        );
        AS_CHECK(r, "vec3 type");

        // -----------------------------------------------------------------------------------------------------------------
        // Behaviors
        // -----------------------------------------------------------------------------------------------------------------

        r = engine->RegisterObjectBehaviour(
            "vec3",
            asBEHAVE_CONSTRUCT,
            "void f()",
            asFUNCTION(Vec3Constructor),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec3 constructor");

        r = engine->RegisterObjectBehaviour(
            "vec3",
            asBEHAVE_CONSTRUCT,
            "void f(float, float, float)",
            asFUNCTION(Vec3ConstructorXYZ),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec3 constructor xyz");

        // -----------------------------------------------------------------------------------------------------------------
        // Properties
        // -----------------------------------------------------------------------------------------------------------------

        r = engine->RegisterObjectProperty(
            "vec3",
            "float x",
            asOFFSET(glm::vec3, x)
        );
        AS_CHECK(r, "vec3.x");

        r = engine->RegisterObjectProperty(
            "vec3",
            "float y",
            asOFFSET(glm::vec3, y)
        );
        AS_CHECK(r, "vec3.y");

        r = engine->RegisterObjectProperty(
            "vec3",
            "float z",
            asOFFSET(glm::vec3, z)
        );
        AS_CHECK(r, "vec3.z");

        // -----------------------------------------------------------------------------------------------------------------
        // Methods
        // -----------------------------------------------------------------------------------------------------------------

        r = engine->RegisterObjectMethod(
            "vec3",
            "vec3 opAdd(const vec3 &in) const",
            asFUNCTION(Vec3Add),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec3 add");

        r = engine->RegisterObjectMethod(
            "vec3",
            "vec3 opSub(const vec3 &in) const",
            asFUNCTION(Vec3Sub),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec3 sub");

        r = engine->RegisterObjectMethod(
            "vec3",
            "vec3 opMul(float) const",
            asFUNCTION(Vec3MulF),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec3 mul");

        r = engine->RegisterObjectMethod(
            "vec3",
            "vec3 opMul_r(float) const",
            asFUNCTION(Vec3MulF),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec3 mul");

        r = engine->RegisterObjectMethod(
            "vec3",
            "vec3 opMul(const vec3 &in) const",
            asFUNCTION(Vec3MulV),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec3 mul");

        r = engine->RegisterObjectMethod(
            "vec3",
            "vec3 opMulAssign(float)",
            asFUNCTION(Vec3MulAssign),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec3 mulAssign");

        r = engine->RegisterObjectMethod(
            "vec3",
            "vec3 opDiv(const vec3 &in) const",
            asFUNCTION(Vec3Div),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec3 div");
    }

    void RegisterVec2(asIScriptEngine *engine) {
        int r;

        r = engine->RegisterObjectType(
            "vec2",
            sizeof(glm::vec2),
            asOBJ_VALUE | asGetTypeTraits<glm::vec2>() | asOBJ_APP_CLASS_ALLFLOATS | asOBJ_POD
        );
        AS_CHECK(r, "vec2 type");

        // -----------------------------------------------------------------------------------------------------------------
        // Behaviors
        // -----------------------------------------------------------------------------------------------------------------

        r = engine->RegisterObjectBehaviour(
            "vec2",
            asBEHAVE_CONSTRUCT,
            "void f()",
            asFUNCTION(Vec2Constructor),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec2 constructor");

        r = engine->RegisterObjectBehaviour(
            "vec2",
            asBEHAVE_CONSTRUCT,
            "void f(float x, float y)",
            asFUNCTION(Vec2ConstructorXY),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec2 constructor xy");

        // -----------------------------------------------------------------------------------------------------------------
        // Properties
        // -----------------------------------------------------------------------------------------------------------------

        r = engine->RegisterObjectProperty(
            "vec2",
            "float x",
            asOFFSET(glm::vec2, x)
        );
        AS_CHECK(r, "vec2.x");

        r = engine->RegisterObjectProperty(
            "vec2",
            "float y",
            asOFFSET(glm::vec2, y)
        );
        AS_CHECK(r, "vec2.y");

        // -----------------------------------------------------------------------------------------------------------------
        // Methods
        // -----------------------------------------------------------------------------------------------------------------

        r = engine->RegisterObjectMethod(
            "vec2",
            "vec2 opAdd(const vec2 &in) const",
            asFUNCTION(Vec2Add),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec2 add");

        r = engine->RegisterObjectMethod(
            "vec2",
            "vec2 opSub(const vec2 &in) const",
            asFUNCTION(Vec2Sub),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec2 sub");

        r = engine->RegisterObjectMethod(
            "vec2",
            "vec2 opMul(float) const",
            asFUNCTION(Vec2MulF),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec2 mul");

        r = engine->RegisterObjectMethod(
            "vec2",
            "vec2 opMul_r(float) const",
            asFUNCTION(Vec2MulF),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec2 mul");

        r = engine->RegisterObjectMethod(
            "vec2",
            "vec2 opMul(const vec2 &in) const",
            asFUNCTION(Vec2MulV),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec2 mul");

        r = engine->RegisterObjectMethod(
            "vec2",
            "vec2 opMulAssign(float)",
            asFUNCTION(Vec2MulAssign),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec2 mulAssign");

        r = engine->RegisterObjectMethod(
            "vec2",
            "vec2 opDiv(const vec2 &in) const",
            asFUNCTION(Vec2Div),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "vec2 div");
    }

    void RegisterRigidBodyComponent(asIScriptEngine *engine) {
        int r;

        r = engine->RegisterObjectType(
            "RigidBody",
            0,
            asOBJ_REF | asOBJ_NOCOUNT
        );
        AS_CHECK(r, "RigidBody type");

        r = engine->RegisterObjectMethod(
            "RigidBody",
            "float get_invMass() const property",
            asFUNCTION(RigidBodyGetInvMass),
            asCALL_CDECL_OBJFIRST
        );
        AS_CHECK(r, "RigidBody.get_invMass");

        r = engine->RegisterObjectProperty(
            "RigidBody",
            "vec3 linearVelocity",
            asOFFSET(c_RigidBody, m_linearVelocity)
        );
        AS_CHECK(r, "RigidBody.linearVelocity");
    }

    void RegisterTransformComponent(asIScriptEngine *engine) {
        int r;

        r = engine->RegisterObjectType(
            "Transform",
            0,
            asOBJ_REF | asOBJ_NOCOUNT
        );
        AS_CHECK(r, "Transform type");

        r = engine->RegisterObjectProperty(
            "Transform",
            "vec3 position",
            asOFFSET(c_Transform, position)
        );
        AS_CHECK(r, "Transform.position");

        r = engine->RegisterObjectProperty(
            "Transform",
            "vec3 scale",
            asOFFSET(c_Transform, scale)
        );
        AS_CHECK(r, "Transform.scale");

        r = engine->RegisterObjectMethod(
            "Transform",
            "vec3 get_rotation() const property",
            asFUNCTION(TransformGetRotation),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "Transform.get_rotation");

        r = engine->RegisterObjectMethod(
            "Transform",
            "void set_rotation(const vec3 &in) property",
            asFUNCTION(TransformSetRotation),
            asCALL_CDECL_OBJLAST
        );
        AS_CHECK(r, "Transform.set_rotation");
    }

    void RegisterTagComponent(asIScriptEngine *engine) {
        int r;

        r = engine->RegisterObjectType(
            "TagComponent",
            0,
            asOBJ_REF | asOBJ_NOCOUNT);
        AS_CHECK(r, "TagComponent type");

        r = engine->RegisterObjectProperty(
            "TagComponent",
            "string name",
            asOFFSET(c_Tag, name));
        AS_CHECK(r, "TagComponent.name");
    }

    void RegisterVisibilityComponent(asIScriptEngine *engine) {
        int r;

        r = engine->RegisterObjectType(
            "VisibilityComponent",
            0,
            asOBJ_REF | asOBJ_NOCOUNT);
        AS_CHECK(r, "VisibilityComponent type");

        r = engine->RegisterObjectProperty(
            "VisibilityComponent",
            "bool isActive",
            asOFFSET(c_Visibility, isActive));
        AS_CHECK(r, "VisibilityComponent.isActive");
    }

    void RegisterCameraOrientationComponent(asIScriptEngine *engine) {
        int r;

        r = engine->RegisterObjectType(
            "CameraOrientation",
            0,
            asOBJ_REF | asOBJ_NOCOUNT);
        AS_CHECK(r, "CameraOrientation type");

        r = engine->RegisterObjectProperty(
            "CameraOrientation",
            "float yaw",
            asOFFSET(c_CameraOrientation, yaw));
        AS_CHECK(r, "CameraOrientation.yaw");

        r = engine->RegisterObjectProperty(
            "CameraOrientation",
            "float pitch",
            asOFFSET(c_CameraOrientation, pitch));
        AS_CHECK(r, "CameraOrientation.pitch");
    }
}

void asRegisterTypes::Register(asIScriptEngine *engine) {
    RegisterVec4(engine);
    RegisterVec3(engine);
    RegisterVec2(engine);
    RegisterTransformComponent(engine);
    RegisterCameraOrientationComponent(engine);
    RegisterTagComponent(engine);
    RegisterVisibilityComponent(engine);
    RegisterRigidBodyComponent(engine);
}
