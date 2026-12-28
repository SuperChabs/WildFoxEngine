/**
 * @file asRegisterInput.cpp
 * @brief Registration of keyboard, mouse and cursor functions for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asRegisterInput.h"

#include "ASMakro.h"

namespace {
    struct RegContext {
        Window *win;
        Input  *inp;
    };

    RegContext s_ctx{};

    bool IsKeyDown(Input *input, const Key key) {
        return input->IsKeyDown(key);
    }

    bool IsKeyJustPressed(Input *input, const Key key) {
        return input->IsKeyJustPressed(key);
    }

    bool IsKeyReleased(Input *input, const Key key) {
        return input->IsKeyReleased(key);
    }

    glm::vec2 GetMouseDelta(Input *input) {
        return input->GetMouseDelta();
    }

    void SetCursorMode(const int mode, RegContext *ctx) {
        ctx->win->SetCursorMode(mode);
        ctx->inp->ResetFirstMouse();
    }

    void RegisterKeyEnum(asIScriptEngine *engine) {
        struct KeyEntry { const char *name; Key key; };

        constexpr KeyEntry keys[] = {
            {"KEY_W",          Key::KEY_W},
            {"KEY_A",          Key::KEY_A},
            {"KEY_S",          Key::KEY_S},
            {"KEY_D",          Key::KEY_D},
            {"KEY_SPACE",      Key::KEY_SPACE},
            {"KEY_ESCAPE",     Key::KEY_ESCAPE},
            {"KEY_LEFT_SHIFT", Key::KEY_LEFT_SHIFT},
            {"KEY_LEFT",       Key::KEY_LEFT},
            {"KEY_RIGHT",      Key::KEY_RIGHT},
        };

        int r = engine->RegisterEnum("Key");
        AS_CHECK(r, "Key enum");

        for (const auto &[name, key] : keys) {
            r = engine->RegisterEnumValue("Key", name, static_cast<int>(key));
            AS_CHECK(r, name);
        }
    }

    void RegisterCursorEnum(asIScriptEngine *engine) {
        struct ModeEntry { const char *name; int mode; };

        constexpr ModeEntry modes[] = {
            {"DISABLED", GLFW_CURSOR_DISABLED},
            {"HIDDEN",   GLFW_CURSOR_HIDDEN},
            {"CAPTURED", GLFW_CURSOR_CAPTURED},
            {"NORMAL",   GLFW_CURSOR_NORMAL},
        };

        int r = engine->RegisterEnum("CursorMode");
        AS_CHECK(r, "CursorMode enum");

        for (const auto &[name, mode] : modes) {
            r = engine->RegisterEnumValue("CursorMode", name, mode);
            AS_CHECK(r, name);
        }
    }
}

void asRegisterInput::Register(asIScriptEngine *engine, Input *input, Window *window) {
    int r;

    RegisterKeyEnum(engine);

    r = engine->RegisterGlobalFunction(
        "bool IsKeyDown(Key key)",
        asFUNCTIONPR(IsKeyDown, (Input *, Key), bool),
        asCALL_CDECL_OBJFIRST,
        input
    );
    AS_CHECK(r, "IsKeyDown");

    r = engine->RegisterGlobalFunction(
        "bool IsKeyJustPressed(Key key)",
        asFUNCTIONPR(IsKeyJustPressed, (Input *, Key), bool),
        asCALL_CDECL_OBJFIRST,
        input
    );
    AS_CHECK(r, "IsKeyJustPressed");

    r = engine->RegisterGlobalFunction(
        "bool IsKeyReleased(Key key)",
        asFUNCTIONPR(IsKeyReleased, (Input *, Key), bool),
        asCALL_CDECL_OBJFIRST,
        input
    );
    AS_CHECK(r, "IsKeyReleased");

    r = engine->RegisterGlobalFunction(
        "vec2 GetMouseDelta()",
        asFUNCTIONPR(GetMouseDelta, (Input *), glm::vec2),
        asCALL_CDECL_OBJFIRST,
        input
    );
    AS_CHECK(r, "GetMouseDelta");

    RegisterCursorEnum(engine);

    s_ctx = {window, input};

    r = engine->RegisterGlobalFunction(
        "void SetCursorMode(CursorMode mode)",
        asFUNCTIONPR(SetCursorMode, (int, RegContext *), void),
        asCALL_CDECL_OBJLAST,
        &s_ctx
    );
    AS_CHECK(r, "SetCursorMode");
}
