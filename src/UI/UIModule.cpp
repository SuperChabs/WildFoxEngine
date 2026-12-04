#include "UIModule.h"

#include <string>

#include "core/CoreModule.h"
#include "core/logging/Logger.h"
#include "resource/ResourceModule.h"
#include "rendering/RenderingModule.h"
#include "scene/SceneModule.h"

UIModule::UIModule(ECSWorld *ecs, SceneManager *sceneManager, ModuleManager *mm, GLFWwindow *window)
    : ecs(ecs), mm(mm), window(window), m_sceneManager(sceneManager) {
    if (!ecs) Logger::Log(LogLevel::ERROR, "UIModule: ecs is null!");
}

bool UIModule::OnInitialize() {
    try {
        m_imGuiManager = std::make_unique<ImGuiManager>();
        if (!m_imGuiManager->Initialize(window)) {
            Logger::Log(LogLevel::ERROR, "Failed to initialize ImGuiManager");
            return false;
        }

        m_debugOverlay          = std::make_unique<DebugOverlay>();
        m_physicsDebugSystem    = std::make_unique<PhysicsDebugRenderSystem>();
        m_editorCamera          = std::make_unique<EditorCamera>();

        auto &input        = *mm->GetModule<CoreModule>()->GetInput();
        m_cameraController = std::make_unique<UICameraController>(input, *m_editorCamera);

        Logger::Log(LogLevel::INFO, "Successfully created UI Module");

        return true;
    } catch (const std::exception &e) {
        Logger::Log(LogLevel::ERROR, "Exception creating ui module: " + std::string(e.what()));
        return false;
    }
}

void UIModule::Update(float deltaTime) {
    const auto &renderer        = mm->GetModule<RenderingModule>()->GetRenderer();
    const auto &shaderManager   = mm->GetModule<ResourceModule>()->GetShaderManager();
    const auto &matManager      = mm->GetModule<ResourceModule>()->GetMaterialManager();
    const auto &serializer      = mm->GetModule<SceneModule>()->GetSceneSerializer();
    const auto &physicsModule   = mm->GetModule<PhysicsModule>();

    Framebuffer *sceneFB = m_debugOverlay->GetEditorFramebuffer();
    const ImVec2 sceneViewportSize = m_debugOverlay->GetGraphicsViewportSize();
    if (m_debugOverlay->GetEditorViewportWindow()->IsOpen()) {
        sceneFB->Bind();

        renderer->BeginFrame();
        const GpuCamera editorCamera = {
            .view       = m_editorCamera->orientation.GetViewMatrix(m_editorCamera->transform.position),
            .projection = m_editorCamera->camera.GetProjectionMatrix(sceneViewportSize.x / sceneViewportSize.y),
            .cameraPos  = m_editorCamera->transform.position,
            .nearZ      = m_editorCamera->camera.nearPlane
        };

        renderer->Render(editorCamera, static_cast<int>(sceneViewportSize.x), static_cast<int>(sceneViewportSize.y));
        renderer->EndFrame();

        m_physicsDebugSystem->Update(*ecs, *shaderManager, "aabbDebug");

        renderer->GetIcon()->Update(*ecs, *shaderManager, "icon", editorCamera.view);

        sceneFB->Unbind();
    }

    m_cameraController->Update(m_debugOverlay->IsGraphicsViewportHovered());

    m_imGuiManager->BeginFrame();
    m_debugOverlay->Render(ecs, matManager, serializer, *m_editorCamera, physicsModule, m_physicsDebugSystem.get());
    m_imGuiManager->EndFrame();
}

void UIModule::Shutdown() {
    m_imGuiManager->Shutdown();

    m_imGuiManager.reset();
    m_debugOverlay.reset();
}

void UIModule::MouseCallback(GLFWwindow */*window*/, const double xPos, const double yPos) const {
    // camera movement itself is handled by UICameraController
    mm->GetModule<CoreModule>()->GetInput()->UpdateMousePosition(xPos, yPos);
}

const char *UIModule::GetName() const {
    return "UI";
}

bool UIModule::IsRequired() const {
    return true;
}