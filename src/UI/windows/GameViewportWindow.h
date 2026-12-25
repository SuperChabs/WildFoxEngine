#pragma once

#include "IViewportWindow.h"
#include "rendering/core/Framebuffer.h"
#include "UI/style/EditorStyle.h"

class GameViewportWindow : public IViewportWindow {
public:
    static constexpr auto WindowName = ICON_PX_GAMEPAD "  Game###Game";

    void Render(Framebuffer *framebuffer);
};