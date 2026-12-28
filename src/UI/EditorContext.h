/**
 * @file EditorContext.h
 * @brief Engine objects the editor UI works with, gathered once per frame
 *
 * @date 23.12.26
 */

#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

class CoreModule;
class ECSWorld;
class MaterialManager;
class SceneSerializer;
class SceneManager;
class PhysicsModule;
struct EditorCamera;

struct EditorContext {
    ECSWorld        *ecs             = nullptr;
    MaterialManager *materialManager = nullptr;
    SceneSerializer *serializer      = nullptr;
    SceneManager    *sceneManager    = nullptr;
    PhysicsModule   *physicsModule   = nullptr;
    EditorCamera    *editorCamera    = nullptr;
    CoreModule      *coreModule      = nullptr;
    GLFWwindow      *window          = nullptr;
};
