/**
 * @file EditorStyle.cpp
 * @brief Editor theme, fonts and small styled widgets
 *
 * @date 23.12.26
 */

#include "EditorStyle.h"

#include <filesystem>

#include "core/FilePath.h"
#include "core/logging/Logger.h"

namespace fs = std::filesystem;

namespace {
    ImFont *s_monoFont = nullptr;

    ImFont *AddFont(const char *projectRel, const float size, const ImFontConfig *cfg = nullptr) {
        const fs::path path = FilePath::RelativeToAbsolute(projectRel);

        std::error_code ec;
        if (path.empty() || !fs::is_regular_file(path, ec)) {
            Logger::Log(LogLevel::ERROR, std::string("EditorStyle: font not found: ") + projectRel);
            return nullptr;
        }

        return ImGui::GetIO().Fonts->AddFontFromFileTTF(path.string().c_str(), size, cfg);
    }

    ImVec4 WithAlpha(const ImVec4 &c, const float a) { return {c.x, c.y, c.z, a}; }
}

void EditorStyle::LoadFonts() {
    ImGuiIO &io = ImGui::GetIO();

    ImFont *uiFont = AddFont("editor_resources/fonts/NotoSans-Regular.ttf", FontSize);
    if (!uiFont)
        uiFont = io.Fonts->AddFontDefault();

    ImFontConfig iconCfg;
    iconCfg.MergeMode        = true;
    iconCfg.PixelSnapH       = true;
    iconCfg.GlyphMinAdvanceX = IconSize;
    iconCfg.GlyphOffset      = {0.0f, IconOffsetY};
    AddFont("editor_resources/fonts/pixelart-icons-font.ttf", IconSize, &iconCfg);

    s_monoFont = AddFont("editor_resources/fonts/NotoSansMono-Regular.ttf", FontSize);

    io.FontDefault = uiFont;
    ImGui::GetStyle().FontSizeBase = FontSize;
}

ImFont *EditorStyle::MonoFont() {
    return s_monoFont;
}

void EditorStyle::ApplyTheme() {
    ImGuiStyle &style = ImGui::GetStyle();
    ImVec4 *c = style.Colors;

    c[ImGuiCol_Text]         = Cream;
    c[ImGuiCol_TextDisabled] = CreamDim;

    c[ImGuiCol_WindowBg] = Bg0;
    c[ImGuiCol_ChildBg]  = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_PopupBg]  = Bg1;

    c[ImGuiCol_Border]       = Border;
    c[ImGuiCol_BorderShadow] = ImVec4(0, 0, 0, 0);

    c[ImGuiCol_FrameBg]        = Bg2;
    c[ImGuiCol_FrameBgHovered] = Bg3;
    c[ImGuiCol_FrameBgActive]  = Bg4;

    c[ImGuiCol_TitleBg]          = Bg0;
    c[ImGuiCol_TitleBgActive]    = Bg1;
    c[ImGuiCol_TitleBgCollapsed] = Bg0;
    c[ImGuiCol_MenuBarBg]        = Bg1;

    c[ImGuiCol_ScrollbarBg]          = Bg0;
    c[ImGuiCol_ScrollbarGrab]        = Bg3;
    c[ImGuiCol_ScrollbarGrabHovered] = Bg4;
    c[ImGuiCol_ScrollbarGrabActive]  = FoxLo;

    c[ImGuiCol_CheckMark]        = FoxHi;
    c[ImGuiCol_SliderGrab]       = Fox;
    c[ImGuiCol_SliderGrabActive] = FoxHi;

    c[ImGuiCol_Button]        = Bg3;
    c[ImGuiCol_ButtonHovered] = Bg4;
    c[ImGuiCol_ButtonActive]  = FoxLo;

    c[ImGuiCol_Header]        = WithAlpha(FoxLo, 0.65f);
    c[ImGuiCol_HeaderHovered] = Bg4;
    c[ImGuiCol_HeaderActive]  = FoxLo;

    c[ImGuiCol_Separator]        = Border;
    c[ImGuiCol_SeparatorHovered] = BorderHi;
    c[ImGuiCol_SeparatorActive]  = Fox;

    c[ImGuiCol_ResizeGrip]        = WithAlpha(Bg4, 0.5f);
    c[ImGuiCol_ResizeGripHovered] = Bg4;
    c[ImGuiCol_ResizeGripActive]  = FoxLo;

    c[ImGuiCol_Tab]                       = Bg1;
    c[ImGuiCol_TabHovered]                = Bg3;
    c[ImGuiCol_TabSelected]               = Bg2;
    c[ImGuiCol_TabSelectedOverline]       = Fox;
    c[ImGuiCol_TabDimmed]                 = Bg1;
    c[ImGuiCol_TabDimmedSelected]         = Bg2;
    c[ImGuiCol_TabDimmedSelectedOverline] = WithAlpha(Fox, 0.0f);

    c[ImGuiCol_DockingPreview] = WithAlpha(Fox, 0.35f);
    c[ImGuiCol_DockingEmptyBg] = Bg0;

    c[ImGuiCol_TableHeaderBg]     = Bg1;
    c[ImGuiCol_TableBorderStrong] = Border;
    c[ImGuiCol_TableBorderLight]  = WithAlpha(Border, 0.45f);
    c[ImGuiCol_TableRowBg]        = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_TableRowBgAlt]     = WithAlpha(Cream, 0.025f);

    c[ImGuiCol_PlotLines]            = CreamDim;
    c[ImGuiCol_PlotLinesHovered]     = FoxHi;
    c[ImGuiCol_PlotHistogram]        = Fox;
    c[ImGuiCol_PlotHistogramHovered] = FoxHi;

    c[ImGuiCol_TextSelectedBg]        = WithAlpha(Fox, 0.35f);
    c[ImGuiCol_DragDropTarget]        = WithAlpha(FoxHi, 0.9f);
    c[ImGuiCol_NavCursor]             = FoxHi;
    c[ImGuiCol_NavWindowingHighlight] = WithAlpha(Cream, 0.7f);
    c[ImGuiCol_NavWindowingDimBg]     = ImVec4(0, 0, 0, 0.5f);
    c[ImGuiCol_ModalWindowDimBg]      = ImVec4(0, 0, 0, 0.6f);

    style.WindowRounding    = 4.0f;
    style.ChildRounding     = 4.0f;
    style.FrameRounding     = 4.0f;
    style.PopupRounding     = 4.0f;
    style.ScrollbarRounding = 6.0f;
    style.GrabRounding      = 4.0f;
    style.TabRounding       = 4.0f;

    style.WindowBorderSize = 1.0f;
    style.ChildBorderSize  = 1.0f;
    style.PopupBorderSize  = 1.0f;
    style.FrameBorderSize  = 0.0f;
    style.TabBorderSize    = 0.0f;

    style.WindowPadding    = ImVec2(10, 8);
    style.FramePadding     = ImVec2(8, 4);
    style.ItemSpacing      = ImVec2(8, 6);
    style.ItemInnerSpacing = ImVec2(6, 4);
    style.IndentSpacing    = 16.0f;
    style.ScrollbarSize    = 12.0f;
    style.GrabMinSize      = 10.0f;

    style.WindowMenuButtonPosition  = ImGuiDir_None;
    style.DockingNodeHasCloseButton = false;
}

bool EditorStyle::AccentButton(const char *label, const ImVec2 &size) {
    ImGui::PushStyleColor(ImGuiCol_Button,        FoxLo);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Fox);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  FoxHi);
    const bool pressed = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return pressed;
}

bool EditorStyle::ToggleButton(const char *label, const bool active, const ImVec2 &size) {
    if (active) {
        ImGui::PushStyleColor(ImGuiCol_Button,        FoxLo);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Fox);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  FoxHi);
    } else {
        ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0, 0, 0, 0));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Bg3);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  Bg4);
    }

    const bool pressed = ImGui::Button(label, size);
    ImGui::PopStyleColor(3);
    return pressed;
}

bool EditorStyle::ComponentHeader(const char *label, const ImGuiTreeNodeFlags flags, bool *remove) {
    ImGui::PushStyleColor(ImGuiCol_Header,        Bg2);
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, Bg3);
    ImGui::PushStyleColor(ImGuiCol_HeaderActive,  Bg4);
    const bool open = ImGui::CollapsingHeader(label, flags | ImGuiTreeNodeFlags_AllowOverlap);
    ImGui::PopStyleColor(3);

    if (!remove)
        return open;

    const ImVec2 headerMin = ImGui::GetItemRectMin();
    const ImVec2 headerMax = ImGui::GetItemRectMax();
    const float  button    = headerMax.y - headerMin.y;

    ImGui::PushID(label);
    ImGui::OpenPopupOnItemClick("##componentMenu", ImGuiPopupFlags_MouseButtonRight);

    ImGui::SameLine();
    ImGui::SetCursorScreenPos({headerMax.x - button, headerMin.y});

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
    if (ImGui::Button(ICON_PX_MORE_VERTICAL, {button, button}))
        ImGui::OpenPopup("##componentMenu");
    ImGui::PopStyleColor();

    if (ImGui::BeginPopup("##componentMenu")) {
        if (ImGui::MenuItem(ICON_PX_TRASH "  Remove Component"))
            *remove = true;
        ImGui::EndPopup();
    }

    ImGui::PopID();

    return open;
}
