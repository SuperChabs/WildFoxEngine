#pragma once

#include <memory>

#include <glm/glm.hpp>
#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "core/IModule.h"
#include "core/ModuleManager.h"
#include "rendering/Renderer.h"
#include "scene/Skybox.h"
#include "ECS/World.h"
#include "resource/ResourceModule.h"

/// @file RenderingModule.h
/// @brief Module responsible for all graphics and rendering
/// @author SuperChabs
/// @date 2026-02-06

/**
 * @class RenderingModule
 * @brief Encapsulates all rendering functionality
 * 
 * Responsibilities:
 * - Initialize OpenGL context
 * - Create and manage Renderer
 * - Create Skybox
 * - Setup rendering systems
 */
class RenderingModule : public IModule {
    std::unique_ptr<Renderer> renderer;
    std::unique_ptr<Skybox> skybox;

    ResourceModule *resourceModule;

    ECSWorld *ecsWorld = nullptr;
    GLFWwindow *window = nullptr;

    bool hasOpenGL = false;

public:
    RenderingModule(GLFWwindow *win, ECSWorld *ecs, ModuleManager *mm);

    bool OnInitialize() override;
    void Update(float deltaTime) override;
    void Shutdown() override;

    /// @name IModule interface
    /// @{
    [[nodiscard]] const char *GetName() const override { return "Rendering"; }
    [[nodiscard]] bool IsRequired() const override { return false;}
    /// @}

    /// @name Getters
    /// @{
    [[nodiscard]] Renderer *GetRenderer() const { return renderer.get(); }
    [[nodiscard]] Skybox   *GetSkybox() const { return skybox.get(); }
    [[nodiscard]] bool      HasOpenGL() const { return hasOpenGL;}
    /// @}

private:
    bool InitializeOpenGL();
    bool LoadResources() const;
    bool CreateSkybox();
    bool CreateRenderer();
    bool InitializeRenderer() const;
};