#pragma once

#include "ECS/ECSModule.h"
#include "resource/ResourceModule.h"
#include "scene/SceneModule.h"
#include "core/ModuleManager.h"

class EditorCommandHandler {
    ModuleManager  *m_moduleManger;

    ECSModule      *m_ecsModule;
    ResourceModule *m_resModule;
    SceneModule    *m_sceneModule;

public:
    explicit EditorCommandHandler(ModuleManager *mm);

    void RegisterAllCommands();

private:
    void RegisterObjectCommands() const;
    void RegisterLightCommands() const;
    void RegisterSceneCommands() const;
};