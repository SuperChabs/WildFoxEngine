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

    r = engine->RegisterObjectProperty(
        "UIRect",
        "vec2 position",
        asOFFSET(c_UIRect, position)
    );
    AS_CHECK(r, "UIRect.position");

    r = engine->RegisterObjectProperty(
        "UIRect",
        "vec2 size",
        asOFFSET(c_UIRect, size)
    );
    AS_CHECK(r, "UIRect.size");
}
