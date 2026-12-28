#include "EditorViewportWindow.h"

#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/matrix_decompose.hpp>

#include "core/logging/Logger.h"
#include "UI/EditorCamera.h"
#include "UI/EditorPicking.h"
#include "ECS/components/Rendering.h"
#include "ECS/components/UI.h"

void EditorViewportWindow::Render(ECSWorld &ecs, entt::entity &selected, Framebuffer *framebuffer,
                                  EditorCamera *editorCamera) {
    if (!isOpen) return;

    auto &orientation = editorCamera->orientation;
    auto &transform   = editorCamera->transform;
    auto &camera      = editorCamera->camera;

    ImGui::SetNextWindowSize({800, 650}, ImGuiCond_FirstUseEver);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});

    m_manipulated = false;

    isVisible = ImGui::Begin(WindowName, &isOpen, ViewportFlags);
    if (!isVisible) {
        isHovered = isFocused = false;
        ImGui::End();
        ImGui::PopStyleVar();
        return;
    }

    isHovered = ImGui::IsWindowHovered();
    isFocused = ImGui::IsWindowFocused();

    RenderHeader();

    ImVec2 size = ImGui::GetContentRegionAvail();

    if (size.x > 0 && size.y > 0 &&
        (size.x != viewportSize.x || size.y != viewportSize.y)) {
        viewportSize = size;
        if (framebuffer)
            framebuffer->Resize(static_cast<int>(size.x), static_cast<int>(size.y));

        Logger::Log(LogLevel::INFO, "Viewport resized to " +
                                    std::to_string(static_cast<int>(size.x)) + "x" + std::to_string(
                                        static_cast<int>(size.y)));
    }

    viewportPos = ImGui::GetCursorScreenPos();

    if (framebuffer) {
        ImGui::Image(
            framebuffer->GetTextureID(),
            size,
            {0, 1},
            {1, 0}
        );
        const bool imageHovered = ImGui::IsItemHovered();

        const bool uiGizmoBusy = RenderUIRectGizmo(ecs, selected);

        RenderToolShelf();

        if (selected != entt::null && ecs.IsValid(selected) && ecs.HasComponent<c_Transform>(selected) &&
            !ecs.HasComponent<c_UIRect>(selected)) {
            ImGuizmo::SetOrthographic(false);
            ImGuizmo::SetDrawlist();
            ImGuizmo::SetRect(viewportPos.x, viewportPos.y, viewportSize.x, viewportSize.y);

            float aspect = size.x / size.y;
            glm::mat4 cameraView = orientation.GetViewMatrix(transform.position);
            glm::mat4 cameraProj = camera.GetProjectionMatrix(aspect);

            auto &tc = ecs.GetComponent<c_Transform>(selected);
            glm::mat4 trans = tc.GetModelMatrix();

            ImGuizmo::Manipulate(
                glm::value_ptr(cameraView),
                glm::value_ptr(cameraProj),
                static_cast<ImGuizmo::OPERATION>(m_GizmoOperation),
                static_cast<ImGuizmo::MODE>(m_GizmoMode),
                glm::value_ptr(trans)
            );

            if (ImGuizmo::IsUsing()) {
                m_manipulated = true;
                UpdateTransformFromMatrix(tc, trans);
                if (ecs.HasComponent<c_CameraOrientation>(selected)) {
                    auto &orient = ecs.GetComponent<c_CameraOrientation>(selected);
                    orient.yaw = tc.rotation.y;
                    orient.pitch = tc.rotation.x;
                }
            }
        }

        ImGuizmo::SetDrawlist();
        ImGuizmo::SetRect(viewportPos.x, viewportPos.y, viewportSize.x, viewportSize.y);

        glm::mat4 view = orientation.GetViewMatrix(transform.position);
        glm::mat4 before = view;

        constexpr float gizmoSize = 128.0f;
        constexpr float pivotDistance = 16.0f;

        ImGuizmo::ViewManipulate(glm::value_ptr(view), pivotDistance,
            ImVec2(viewportPos.x + viewportSize.x - gizmoSize, viewportPos.y),
            ImVec2(gizmoSize, gizmoSize), 0x10101010);

        if (view != before) {
            SetFromViewMatrix(transform, orientation, view);
            Focus(ecs, selected, *editorCamera);
        }

        if (imageHovered && !uiGizmoBusy) {
            const ImVec2 cubeMin(viewportPos.x + viewportSize.x - gizmoSize, viewportPos.y);
            const ImVec2 cubeMax(cubeMin.x + gizmoSize, cubeMin.y + gizmoSize);
            // HUD lies on top of the scene, so it wins the click
            const bool pickedUI = !ImGui::IsMouseHoveringRect(cubeMin, cubeMax) && PickUIRect(ecs, selected);
            if (!pickedUI)
                HandlePicking(ecs, selected, before, camera.GetProjectionMatrix(size.x / size.y), camera.farPlane,
                              cubeMin, cubeMax);
        }

    } else {
        ImGui::Text("Framebuffer error");
    }

    ImGui::End();
    ImGui::PopStyleVar();
}

void EditorViewportWindow::RenderHeader() {
    const float  height = ImGui::GetFrameHeight() + 6.0f;
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    const float  width  = ImGui::GetContentRegionAvail().x;

    ImGui::GetWindowDrawList()->AddRectFilled(origin, {origin.x + width, origin.y + height},
                                              ImGui::GetColorU32(EditorStyle::Bg1));

    ImGui::SetCursorScreenPos({origin.x + 6.0f, origin.y + 3.0f});

    const bool  local   = m_GizmoMode == ImGuizmo::LOCAL;
    const char *preview = local ? ICON_PX_BOX " Local" : ICON_PX_GLOBE " Global";

    ImGui::SetNextItemWidth(120.0f);
    if (ImGui::BeginCombo("##orientation", preview)) {
        if (ImGui::Selectable(ICON_PX_GLOBE " Global", !local))
            m_GizmoMode = ImGuizmo::WORLD;
        if (ImGui::Selectable(ICON_PX_BOX " Local", local))
            m_GizmoMode = ImGuizmo::LOCAL;
        ImGui::EndCombo();
    }
    ImGui::SetItemTooltip("Transform orientation");

    ImGui::SetCursorScreenPos({origin.x, origin.y + height});
}

void EditorViewportWindow::RenderToolShelf() {
    struct Tool { const char *icon; const char *tooltip; int op; };

    constexpr Tool tools[] = {
        {ICON_PX_MOVE,   "Move (W)",   ImGuizmo::TRANSLATE},
        {ICON_PX_RELOAD, "Rotate (E)", ImGuizmo::ROTATE},
        {ICON_PX_SCALE,  "Scale (R)",  ImGuizmo::SCALE},
    };

    constexpr float button  = 34.0f;
    constexpr float padding = 4.0f;
    constexpr float margin  = 8.0f;

    const float  spacing = ImGui::GetStyle().ItemSpacing.y;
    const ImVec2 min     = {viewportPos.x + margin, viewportPos.y + margin};
    const ImVec2 max     = {min.x + button + padding * 2.0f,
                            min.y + button * std::size(tools) + spacing * (std::size(tools) - 1) + padding * 2.0f};

    ImGui::GetWindowDrawList()->AddRectFilled(min, max, ImGui::GetColorU32(ImVec4(EditorStyle::Bg1.x, EditorStyle::Bg1.y, EditorStyle::Bg1.z, 0.9f)),
                                              ImGui::GetStyle().FrameRounding);

    ImVec2 cursor = {min.x + padding, min.y + padding};

    for (const auto &[icon, tooltip, op] : tools) {
        ImGui::SetCursorScreenPos(cursor);

        if (EditorStyle::ToggleButton(icon, m_GizmoOperation == op, {button, button}))
            m_GizmoOperation = op;
        ImGui::SetItemTooltip("%s", tooltip);

        cursor.y += button + spacing;
    }
}

void EditorViewportWindow::UpdateTransformFromMatrix(c_Transform &tc, const glm::mat4 &matrix) {
    glm::vec3 skew;
    glm::vec4 perspective;
    glm::decompose(matrix, tc.scale, tc.rotation, tc.position, skew, perspective);
    tc.rotation = glm::normalize(tc.rotation);
}

void EditorViewportWindow::SetFromViewMatrix(c_Transform& t, c_CameraOrientation& o, const glm::mat4& view)
{
    glm::mat4 inv = glm::inverse(view);

    t.position = glm::vec3(inv[3]);
    const glm::vec3 forward = glm::normalize(-glm::vec3(inv[2]));

    o.yaw   = glm::degrees(std::atan2(forward.z, forward.x));
    o.pitch = glm::clamp(glm::degrees(std::asin(forward.y)), -89.0f, 89.0f);
}

void EditorViewportWindow::Focus(ECSWorld &ecs, const entt::entity target, EditorCamera &editorCamera) {
    if (target == entt::null || !ecs.IsValid(target) || !ecs.HasComponent<c_Transform>(target))
        return;

    const glm::mat4 world  = ecs.GetGlobalTransform(target);
    const glm::vec3 center = glm::vec3(world[3]);

    const auto &tc     = ecs.GetComponent<c_Transform>(target);
    const float radius = glm::max(tc.scale.x, glm::max(tc.scale.y, tc.scale.z));

    editorCamera.distance           = glm::max(radius * 3.0f, 3.0f);
    editorCamera.pivot              = center;
    editorCamera.transform.position = center - editorCamera.orientation.GetFront() * editorCamera.distance;
}

void EditorViewportWindow::HandlePicking(ECSWorld &ecs, entt::entity &selected, const glm::mat4 &view,
        const glm::mat4 &proj, float farPlane, ImVec2 viewCubeMin, ImVec2 viewCubeMax) const {
    if (!ImGui::IsMouseClicked(ImGuiMouseButton_Left))
        return;

    // clicks on the tool shelf or the gizmos must not change the selection
    if (ImGui::IsAnyItemHovered())
        return;
    if (ImGuizmo::IsUsingAny() || ImGuizmo::IsViewManipulateHovered())
        return;
    if (selected != entt::null && ImGuizmo::IsOver())
        return;
    if (ImGui::IsMouseHoveringRect(viewCubeMin, viewCubeMax))
        return;

    const Ray ray = EditorPicking::ScreenToRay(ImGui::GetMousePos(), viewportPos, viewportSize, view, proj);
    const RayCastHit hit = EditorPicking::Pick(ecs, ray, farPlane);

    selected = hit.entity != entt::null ? EditorPicking::ResolveSelectable(ecs, hit.entity) : entt::null;
}

// ---------------------------------------------------------------------------
// UI rect gizmo: c_UIRect lives in 0..1 of the viewport, top-left corner, y down
// ---------------------------------------------------------------------------

ImVec2 EditorViewportWindow::UIToScreen(const glm::vec2 &p) const {
    return {viewportPos.x + p.x * viewportSize.x, viewportPos.y + p.y * viewportSize.y};
}

bool EditorViewportWindow::RenderUIRectGizmo(ECSWorld &ecs, const entt::entity selected) {
    if (selected == entt::null || !ecs.IsValid(selected) || !ecs.HasComponent<c_UIRect>(selected)) {
        m_uiDragAxis = UIAxis::None;
        return false;
    }

    constexpr float length   = 70.0f;
    constexpr float head     = 10.0f;
    constexpr float grab     = 7.0f;
    constexpr float handle   = 6.0f;

    auto &uiTrans = ecs.GetComponent<c_UITransform>(selected);
    auto *dl      = ImGui::GetWindowDrawList();

    const ImVec2 min    = UIToScreen(uiTrans.position);
    const ImVec2 max    = UIToScreen(uiTrans.position + uiTrans.size);
    const ImVec2 origin = {(min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f};
    const ImVec2 xEnd   = {origin.x + length, origin.y};
    const ImVec2 yEnd   = {origin.x, origin.y + length};
    const ImVec2 mouse  = ImGui::GetMousePos();

    dl->AddRect(min, max, IM_COL32(255, 170, 40, 255), 0.0f, 0, 1.5f);

    if (m_GizmoOperation == ImGuizmo::ROTATE)
        return false;

    UIAxis hovered = UIAxis::None;
    if (isHovered && m_uiDragAxis == UIAxis::None) {
        if (std::abs(mouse.x - origin.x) <= handle + 2.0f && std::abs(mouse.y - origin.y) <= handle + 2.0f)
            hovered = UIAxis::Both;
        else if (mouse.x >= origin.x && mouse.x <= xEnd.x + head && std::abs(mouse.y - origin.y) <= grab)
            hovered = UIAxis::X;
        else if (mouse.y >= origin.y && mouse.y <= yEnd.y + head && std::abs(mouse.x - origin.x) <= grab)
            hovered = UIAxis::Y;
    }

    if (hovered != UIAxis::None && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
        m_uiDragAxis = hovered;

    if (m_uiDragAxis != UIAxis::None) {
        if (!ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
            m_uiDragAxis = UIAxis::None;
        } else {
            const ImVec2 d = ImGui::GetIO().MouseDelta;
            glm::vec2 delta = {d.x / viewportSize.x, d.y / viewportSize.y};
            if (m_uiDragAxis == UIAxis::X) delta.y = 0.0f;
            if (m_uiDragAxis == UIAxis::Y) delta.x = 0.0f;

            if (m_GizmoOperation == ImGuizmo::SCALE)
                uiTrans.size = glm::max(uiTrans.size + delta, glm::vec2(0.001f));
            else
                uiTrans.position += delta;

            m_manipulated = true;
        }
    }

    const UIAxis active = m_uiDragAxis != UIAxis::None ? m_uiDragAxis : hovered;
    const auto   color  = [&](const UIAxis axis, const ImU32 base) {
        return active == axis ? IM_COL32(255, 230, 60, 255) : base;
    };

    const ImU32 xColor = color(UIAxis::X, IM_COL32(230, 70, 70, 255));
    const ImU32 yColor = color(UIAxis::Y, IM_COL32(90, 200, 90, 255));
    const bool  scale  = m_GizmoOperation == ImGuizmo::SCALE;

    dl->AddLine(origin, xEnd, xColor, 2.5f);
    dl->AddLine(origin, yEnd, yColor, 2.5f);

    if (scale) {
        dl->AddRectFilled({xEnd.x - head * 0.5f, xEnd.y - head * 0.5f}, {xEnd.x + head * 0.5f, xEnd.y + head * 0.5f}, xColor);
        dl->AddRectFilled({yEnd.x - head * 0.5f, yEnd.y - head * 0.5f}, {yEnd.x + head * 0.5f, yEnd.y + head * 0.5f}, yColor);
    } else {
        dl->AddTriangleFilled({xEnd.x + head, xEnd.y}, {xEnd.x, xEnd.y - head * 0.6f}, {xEnd.x, xEnd.y + head * 0.6f}, xColor);
        dl->AddTriangleFilled({yEnd.x, yEnd.y + head}, {yEnd.x + head * 0.6f, yEnd.y}, {yEnd.x - head * 0.6f, yEnd.y}, yColor);
    }

    dl->AddRectFilled({origin.x - handle, origin.y - handle}, {origin.x + handle, origin.y + handle},
                      color(UIAxis::Both, IM_COL32(220, 220, 220, 255)));

    return hovered != UIAxis::None || m_uiDragAxis != UIAxis::None;
}

bool EditorViewportWindow::PickUIRect(ECSWorld &ecs, entt::entity &selected) const {
    if (!ImGui::IsMouseClicked(ImGuiMouseButton_Left) || ImGui::IsAnyItemHovered())
        return false;

    const ImVec2 mouse = ImGui::GetMousePos();
    entt::entity hit   = entt::null;

    ecs.Each<c_UITransform, c_Visibility>(
        [&](const entt::entity e, const c_UITransform &t, const c_Visibility &v) {
            if (!v.isActive || !v.visible) return;

            const ImVec2 min = UIToScreen(t.position);
            const ImVec2 max = UIToScreen(t.position + t.size);

            if (mouse.x >= min.x && mouse.x <= max.x && mouse.y >= min.y && mouse.y <= max.y)
                hit = e;
        }
    );

    if (hit == entt::null) return false;

    selected = hit;
    return true;
}
