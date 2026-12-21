#pragma once

#include <angelscript.h>
#include <string>

#include "ASMakro.h"
#include "scene/SceneManager.h"

inline void LoadScene(SceneManager *sceneManager, const std::string &name) {
    if (!sceneManager) return;
    sceneManager->RequestSceneLoad(name);
}

inline void RegisterScene(asIScriptEngine *engine, SceneManager *sceneManager) {
    const int r = engine->RegisterGlobalFunction(
        "void LoadScene(const string &in)",
        asFUNCTIONPR(LoadScene, (SceneManager *, const std::string &), void),
        asCALL_CDECL_OBJFIRST,
        sceneManager
    );
    AS_CHECK(r, "LoadScene");
}
