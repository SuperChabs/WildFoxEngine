/**
 * @file asRegisterScene.cpp
 * @brief Registration of scene functions for scripting
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#include "asRegisterScene.h"

#include <string>

#include "ASMakro.h"
#include "asScriptError.h"

namespace {
    void LoadScene(SceneManager *sceneManager, const std::string &name) {
        if (!sceneManager) {
            asScriptError::Report("LoadScene", "scene manager is not available, '" + name + "' not loaded");
            return;
        }

        sceneManager->RequestSceneLoad(name);
    }
}

void asRegisterScene::Register(asIScriptEngine *engine, SceneManager *sceneManager) {
    const int r = engine->RegisterGlobalFunction(
        "void LoadScene(const string &in)",
        asFUNCTIONPR(LoadScene, (SceneManager *, const std::string &), void),
        asCALL_CDECL_OBJFIRST,
        sceneManager
    );
    AS_CHECK(r, "LoadScene");
}
