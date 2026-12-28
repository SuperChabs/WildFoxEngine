#include "DebugOverlay.h"

#include <algorithm>
#include <cctype>
#include <functional>

#include "ECS/components/Audio.h"
#include "ECS/components/Icon.h"
#include "ECS/components/Light.h"
#include "ECS/components/Metadata.h"
#include "ECS/components/Physics.h"
#include "ECS/components/Rendering.h"
#include "ECS/components/Script.h"
#include "ECS/components/UI.h"
#include "UI/style/EditorStyle.h"
#include "panels/componentPanels/UIRectPanel.h"
#include "panels/componentPanels/uiTransformPanel.h"

namespace {
    bool ContainsIgnoreCase(const std::string &text, const std::string &pattern) {
        const auto it = std::ranges::search(text, pattern, [](const char a, const char b) {
            return std::tolower(static_cast<unsigned char>(a)) == std::tolower(static_cast<unsigned char>(b));
        });

        return !it.empty();
    }
}

// ---------------------------------------------------------------------------
// Hierarchy
// ---------------------------------------------------------------------------

void DebugOverlay::RenderHierarchyTab() {
    auto *ecs = m_ctx.ecs;

    ImGui::SetNextItemWidth(-ImGui::GetFrameHeight() - ImGui::GetStyle().ItemSpacing.x);
    ImGui::InputTextWithHint("##search", ICON_PX_SEARCH "  Search", m_hierarchySearch, sizeof(m_hierarchySearch));

    ImGui::SameLine();
    if (EditorStyle::ToggleButton("Az", m_sortAlphabetically, {ImGui::GetFrameHeight(), ImGui::GetFrameHeight()}))
        m_sortAlphabetically = !m_sortAlphabetically;
    ImGui::SetItemTooltip("Sort alphabetically");

    ImGui::Separator();

    ImGui::BeginChild("##entities");

    entt::entity toDelete = entt::null;
    std::pair<entt::entity, entt::entity> toAdopt = {entt::null, entt::null};

    if (const std::string filter = m_hierarchySearch; !filter.empty()) {
        RenderFilteredEntities(filter);
    } else {
        std::vector<entt::entity> roots;

        ecs->Each<c_Tag, c_ID>([&](const entt::entity e, c_Tag &, c_ID &) {
            if (ecs->HasComponent<c_Hierarchy>(e) && ecs->GetComponent<c_Hierarchy>(e).HasParent())
                return;

            roots.push_back(e);
        });

        if (m_sortAlphabetically)
            std::ranges::sort(roots, [&](const entt::entity a, const entt::entity b) {
                return ecs->GetComponent<c_Tag>(a).name < ecs->GetComponent<c_Tag>(b).name;
            });

        for (const auto e : roots)
            RenderEntityNode(e, toDelete, toAdopt);
    }

    // the empty space below the tree: drop here to unparent, click to deselect, right click to create
    ImVec2 rest = ImGui::GetContentRegionAvail();
    rest.y = std::max(rest.y, ImGui::GetFrameHeight() * 2.0f);

    ImGui::InvisibleButton("##hierarchyEmpty", rest);

    if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
        m_selected = entt::null;

    if (ImGui::BeginDragDropTarget()) {
        if (const ImGuiPayload *payload = ImGui::AcceptDragDropPayload("ENTITY_NODE")) {
            ecs->ClearParent(*static_cast<const entt::entity *>(payload->Data));
            MarkDirty();
        }
        ImGui::EndDragDropTarget();
    }

    ImGui::OpenPopupOnItemClick("##hierarchyCtx", ImGuiPopupFlags_MouseButtonRight);
    RenderHierarchyContextMenu();

    ImGui::EndChild();

    m_revealSelected = false;

    if (toDelete != entt::null) {
        if (m_selected == toDelete) m_selected = entt::null;
        ecs->DestroyEntity(toDelete);
        MarkDirty();
    }

    if (toAdopt.first != entt::null && toAdopt.second != entt::null) {
        ecs->SetParent(toAdopt.first, toAdopt.second);
        MarkDirty();
    }
}

void DebugOverlay::RenderHierarchyContextMenu() {
    if (!ImGui::BeginPopup("##hierarchyCtx")) return;

    ImGui::TextDisabled("Create");
    RenderCreateMenuItems(entt::null);

    ImGui::EndPopup();
}

void DebugOverlay::RenderFilteredEntities(const std::string &filter) {
    auto *ecs = m_ctx.ecs;

    std::vector<entt::entity> matches;
    ecs->Each<c_Tag, c_ID>([&](const entt::entity e, c_Tag &tag, c_ID &) {
        if (ContainsIgnoreCase(tag.name, filter))
            matches.push_back(e);
    });

    std::ranges::sort(matches, [&](const entt::entity a, const entt::entity b) {
        return ecs->GetComponent<c_Tag>(a).name < ecs->GetComponent<c_Tag>(b).name;
    });

    if (matches.empty())
        ImGui::TextDisabled("No entities match '%s'", filter.c_str());

    for (const auto e : matches) {
        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen |
                                   ImGuiTreeNodeFlags_SpanAvailWidth;
        if (m_selected == e)
            flags |= ImGuiTreeNodeFlags_Selected;

        RenderEntityLabel(e, flags);

        if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
            Select(e);
    }
}

bool DebugOverlay::RenderEntityLabel(const entt::entity e, const ImGuiTreeNodeFlags flags) {
    auto &tag = m_ctx.ecs->GetComponent<c_Tag>(e);

    if (m_renaming != e)
        return ImGui::TreeNodeEx(reinterpret_cast<void *>(static_cast<intptr_t>(e)), flags, "%s", tag.name.c_str());

    const bool open = ImGui::TreeNodeEx(reinterpret_cast<void *>(static_cast<intptr_t>(e)),
                                        flags | ImGuiTreeNodeFlags_AllowOverlap, "%s", "");
    ImGui::SameLine();

    if (m_focusRename) {
        ImGui::SetKeyboardFocusHere();
        m_focusRename = false;
    }

    ImGui::SetNextItemWidth(-1.0f);
    const bool commit = ImGui::InputText("##rename", m_renameBuf, sizeof(m_renameBuf),
                                         ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);

    if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
        m_renaming = entt::null;
    } else if (commit || ImGui::IsItemDeactivated()) {
        if (m_renameBuf[0] != '\0' && tag.name != m_renameBuf) {
            tag.name = m_renameBuf;
            MarkDirty();
        }
        m_renaming = entt::null;
    }

    return open;
}

void DebugOverlay::RenderEntityNode(const entt::entity e, entt::entity &toDelete,
                                    std::pair<entt::entity, entt::entity> &parentChild) {
    auto *ecs = m_ctx.ecs;
    if (!ecs->IsValid(e)) return;

    const bool hasChildren = ecs->HasComponent<c_Hierarchy>(e) && ecs->GetComponent<c_Hierarchy>(e).HasChildren();

    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick |
                               ImGuiTreeNodeFlags_SpanAvailWidth;
    if (!hasChildren)
        flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    if (m_selected == e)
        flags |= ImGuiTreeNodeFlags_Selected;

    if (m_revealSelected && hasChildren && IsAncestorOf(e, m_selected))
        ImGui::SetNextItemOpen(true);

    const bool open = RenderEntityLabel(e, flags);

    if (m_revealSelected && m_selected == e)
        ImGui::SetScrollHereY(0.5f);

    if (m_renaming != e) {
        if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
            Select(e);

        if (!hasChildren && ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
            BeginRename(e);

        if (ImGui::BeginDragDropSource()) {
            ImGui::SetDragDropPayload("ENTITY_NODE", &e, sizeof(entt::entity));
            ImGui::TextUnformatted(ecs->GetComponent<c_Tag>(e).name.c_str());
            ImGui::EndDragDropSource();
        }

        if (ImGui::BeginDragDropTarget()) {
            if (const ImGuiPayload *payload = ImGui::AcceptDragDropPayload("ENTITY_NODE"))
                parentChild = {*static_cast<const entt::entity *>(payload->Data), e};
            ImGui::EndDragDropTarget();
        }

        if (ImGui::BeginPopupContextItem()) {
            Select(e);

            if (ImGui::MenuItem(ICON_PX_PENCIL "  Rename", "F2"))
                BeginRename(e);

            // TODO: enable once ECSWorld can clone an entity
            ImGui::MenuItem(ICON_PX_COPY "  Duplicate", "Ctrl+D", false, false);

            if (ImGui::MenuItem(ICON_PX_TARGET "  Focus", "F") && m_ctx.editorCamera)
                EditorViewportWindow::Focus(*ecs, e, *m_ctx.editorCamera);

            ImGui::Separator();

            if (ImGui::BeginMenu(ICON_PX_PLUS "  Create Child")) {
                RenderCreateMenuItems(e);
                ImGui::EndMenu();
            }

            const bool hasParent = ecs->HasComponent<c_Hierarchy>(e) && ecs->GetComponent<c_Hierarchy>(e).HasParent();
            if (ImGui::MenuItem(ICON_PX_UNLINK "  Unparent", nullptr, false, hasParent)) {
                ecs->ClearParent(e);
                MarkDirty();
            }

            ImGui::Separator();

            if (ImGui::MenuItem(ICON_PX_TRASH "  Delete", "Del"))
                toDelete = e;

            ImGui::EndPopup();
        }
    }

    if (open && hasChildren) {
        ecs->ForEachChild(e, [&](const entt::entity child) {
            RenderEntityNode(child, toDelete, parentChild);
        });

        ImGui::TreePop();
    }
}

bool DebugOverlay::IsAncestorOf(const entt::entity ancestor, entt::entity e) {
    auto *ecs = m_ctx.ecs;

    while (e != entt::null && ecs->IsValid(e) && ecs->HasComponent<c_Hierarchy>(e)) {
        e = ecs->GetComponent<c_Hierarchy>(e).parent;
        if (e == ancestor)
            return true;
    }

    return false;
}

// ---------------------------------------------------------------------------
// Inspector
// ---------------------------------------------------------------------------

void DebugOverlay::RenderInspectorTab() {
    auto *ecs = m_ctx.ecs;

    if (m_selected == entt::null || !ecs->IsValid(m_selected)) {
        ImGui::Spacing();
        ImGui::TextDisabled("Nothing selected");
        ImGui::TextWrapped("Select an entity in the Hierarchy or click it in the Scene view.");
        return;
    }

    if (ecs->HasComponent<c_Tag>(m_selected)) {
        auto &tag = ecs->GetComponent<c_Tag>(m_selected);

        char buf[256];
        std::snprintf(buf, sizeof(buf), "%s", tag.name.c_str());

        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(ICON_PX_BOX);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::InputText("##tag", buf, sizeof(buf)))
            tag.name = buf;
    }

    ImGui::Spacing();

    if (ecs->HasComponent<c_Transform>(m_selected))
        transformPanel.Render(ecs, m_selected);
    if (ecs->HasComponent<c_Material>(m_selected))
        materialPanel.Render(ecs, m_selected, m_ctx.materialManager);
    if (ecs->HasComponent<c_Light>(m_selected))
        lightPanel.Render(ecs, m_selected);
    if (ecs->HasComponent<c_Camera>(m_selected) && ecs->HasComponent<c_CameraOrientation>(m_selected))
        cameraPanel.Render(ecs, m_selected);
    if (ecs->HasComponent<c_AudioSource>(m_selected))
        audioPanel.Render(ecs, m_selected);
    if (ecs->HasComponent<c_Script>(m_selected))
        scriptPanel.Render(ecs, m_selected);
    if (ecs->HasComponent<c_Icon>(m_selected))
        iconPanel.Render(ecs, m_selected);
    if (ecs->HasComponent<c_RigidBody>(m_selected))
        RigidBodyPanel::Render(ecs, m_selected);
    if (ecs->HasComponent<c_Collider>(m_selected))
        colliderPanel.Render(ecs, m_selected);
    if (ecs->HasComponent<c_UIRect>(m_selected))
        UIRectPanel::Render(ecs, m_selected);
    if (ecs->HasComponent<c_UITransform>(m_selected))
        uiTransformPanel::Render(ecs, m_selected);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    const float width = std::min(ImGui::GetContentRegionAvail().x, 240.0f);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (ImGui::GetContentRegionAvail().x - width) * 0.5f);

    if (ImGui::Button(ICON_PX_PLUS "  Add Component", {width, 0})) {
        m_componentSearch[0] = '\0';
        ImGui::OpenPopup("##addComponent");
    }

    RenderAddComponentPopup();
}

void DebugOverlay::RenderAddComponentPopup() {
    if (!ImGui::BeginPopup("##addComponent")) return;

    auto *ecs = m_ctx.ecs;
    const entt::entity e = m_selected;

    struct ComponentEntry {
        const char *name;
        bool present;
        std::function<void()> add;
    };

    const ComponentEntry entries[] = {
        {"Script", ecs->HasComponent<c_Script>(e), [&] { ecs->AddComponent<c_Script>(e); }},
        {"Audio Source", ecs->HasComponent<c_AudioSource>(e), [&] { ecs->AddComponent<c_AudioSource>(e); }},
        {"Material", ecs->HasComponent<c_Material>(e), [&] { ecs->AddComponent<c_Material>(e); }},
        {"Rigid Body", ecs->HasComponent<c_RigidBody>(e), [&] {
            c_RigidBody rb;
            rb.m_invMass         = 0.0f;
            rb.m_linearVelocity  = glm::vec3(0.0f);
            rb.m_angularVelocity = glm::vec3(0.0f);
            rb.m_forceAccum      = glm::vec3(0.0f);
            rb.m_torqueAccum     = glm::vec3(0.0f);
            ecs->AddComponent<c_RigidBody>(e, rb);
        }},
        {"Collider", ecs->HasComponent<c_Collider>(e), [&] {
            c_Collider collider;
            Sphere sphere{};
            sphere.m_radius = 0.5f;
            collider.shape  = sphere;
            ecs->AddComponent<c_Collider>(e, std::move(collider));
        }},
        {"UI Rect", ecs->HasComponent<c_UIRect>(e), [&] {
            ecs->AddComponent<c_UIRect>(e);
            if (!ecs->HasComponent<c_Visibility>(e))
                ecs->AddComponent<c_Visibility>(e);
        }},
        {"UI Transform", ecs->HasComponent<c_UITransform>(e), [&] {
            ecs->AddComponent<c_UITransform>(e);
            if (!ecs->HasComponent<c_Visibility>(e))
                ecs->AddComponent<c_Visibility>(e);
        }},
    };

    if (ImGui::IsWindowAppearing())
        ImGui::SetKeyboardFocusHere();

    ImGui::SetNextItemWidth(220.0f);
    ImGui::InputTextWithHint("##componentSearch", ICON_PX_SEARCH "  Search", m_componentSearch,
                             sizeof(m_componentSearch));
    ImGui::Separator();

    bool any = false;
    for (const auto &[name, present, add] : entries) {
        if (present || !ContainsIgnoreCase(name, m_componentSearch)) continue;

        any = true;
        if (ImGui::Selectable(name)) {
            add();
            MarkDirty();
            ImGui::CloseCurrentPopup();
        }
    }

    if (!any)
        ImGui::TextDisabled("Nothing to add");

    ImGui::EndPopup();
}
