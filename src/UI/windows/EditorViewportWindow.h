#pragma once

#include <imgui.h>
#include <ImGuizmo.h>
#include <glm/glm.hpp>

#include "rendering/core/Framebuffer.h"
#include "ECS/World.h"
#include "IViewportWindow.h"
#include "UI/UICameraController.h"
#include "UI/style/EditorStyle.h"

struct EditorCamera;

class EditorViewportWindow : public IViewportWindow {
    enum class UIAxis { None, X, Y, Both };

    int    m_GizmoOperation = ImGuizmo::TRANSLATE;
    int    m_GizmoMode      = ImGuizmo::LOCAL;
    bool   m_manipulated    = false;
    UIAxis m_uiDragAxis     = UIAxis::None;

public:
    static constexpr auto WindowName = ICON_PX_BOX "  Scene###Scene";

    void Render(ECSWorld &ecs, entt::entity &selected, Framebuffer *framebuffer, EditorCamera *editorCamera);

    [[nodiscard]] ImGuizmo::OPERATION GetGizmoOperation() const { return static_cast<ImGuizmo::OPERATION>(m_GizmoOperation); }
    void SetGizmoOperation(const int op) { m_GizmoOperation = op; }

    [[nodiscard]] ImGuizmo::MODE GetGizmoMode() const { return static_cast<ImGuizmo::MODE>(m_GizmoMode); }
    void SetGizmoMode(const int mode) { m_GizmoMode = mode; }

    /// @brief true if the gizmo changed the selected transform this frame
    [[nodiscard]] bool WasManipulated() const { return m_manipulated; }

    /// @brief Frames the target: the camera orbits around it afterwards
    static void Focus(ECSWorld &ecs, entt::entity target, EditorCamera &editorCamera);

private:
    void RenderHeader();
    void RenderToolShelf();

    [[nodiscard]] ImVec2 UIToScreen(const glm::vec2 &p) const;
    bool RenderUIRectGizmo(ECSWorld &ecs, entt::entity selected);
    bool PickUIRect(ECSWorld &ecs, entt::entity &selected) const;

    static void UpdateTransformFromMatrix(c_Transform &tc, const glm::mat4 &matrix);
    static void SetFromViewMatrix(c_Transform& t, c_CameraOrientation& o, const glm::mat4& view);
    void HandlePicking(ECSWorld &ecs, entt::entity &selected, const glm::mat4 &view, const glm::mat4 &proj,
                       float farPlane, ImVec2 viewCubeMin, ImVec2 viewCubeMax) const;
};
