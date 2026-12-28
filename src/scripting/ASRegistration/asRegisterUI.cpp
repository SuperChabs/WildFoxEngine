/**
 * @file asRegisterUI.cpp
 * @brief Registration of game UI for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asRegisterUI.h"

#include "ASMakro.h"
#include "ECS/components/UI.h"


void asRegisterUI::Register(asIScriptEngine *engine) {
    types::RegisterUIRect(engine);
    types::RegisterUITransform(engine);
}

void asRegisterUI::types::RegisterUITransform(asIScriptEngine *engine) {
    int r;

    r = engine->RegisterObjectType(
        "UIRect",
        0,
        asOBJ_REF | asOBJ_NOCOUNT
    );
    AS_CHECK(r, "UIRect type");

    r = engine->RegisterObjectProperty(
        "UIRect",
        "vec4 color",
        asOFFSET(c_UIRect, color)
    );
    AS_CHECK(r, "UIRect.color");
}

void asRegisterUI::types::RegisterUIRect(asIScriptEngine *engine) {
    int r;

    r = engine->RegisterObjectType(
        "UITransform",
        0,
        asOBJ_REF | asOBJ_NOCOUNT
    );
    AS_CHECK(r, "UITransform type");

    r = engine->RegisterObjectProperty(
        "UITransform",
        "vec2 position",
        asOFFSET(c_UITransform, position)
    );
    AS_CHECK(r, "UITransform.position");

    r = engine->RegisterObjectProperty(
        "UITransform",
        "vec2 size",
        asOFFSET(c_UITransform, size)
    );
    AS_CHECK(r, "UITransform.size");

    r = engine->RegisterObjectProperty(
        "UITransform",
        "vec2 anchor",
        asOFFSET(c_UITransform, anchor)
    );
    AS_CHECK(r, "UITransform.anchor");

    r = engine->RegisterObjectProperty(
        "UITransform",
        "vec2 pivot",
        asOFFSET(c_UITransform, pivot)
    );
    AS_CHECK(r, "UITransform.pivot");
}