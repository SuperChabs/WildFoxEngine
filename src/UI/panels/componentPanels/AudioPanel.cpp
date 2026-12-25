#include "AudioPanel.h"

#include <string>

#include <imgui.h>

#include "ECS/components/Audio.h"
#include "FileSelector.h"
#include "core/FilePath.h"
#include "UI/style/EditorStyle.h"

void AudioPanel::Render(ECSWorld *ecs, entt::entity entity) {
    const bool hasSource = ecs->HasComponent<c_AudioSource>(entity);
    if (!hasSource) return;

    bool remove = false;
    const bool open = EditorStyle::ComponentHeader("Audio", 0, &remove);
    if (remove) {
        ecs->RemoveComponent<c_AudioSource>(entity);
        return;
    }
    if (!open) return;

    if (hasSource)
        RenderSource(ecs, entity);
}

void AudioPanel::RenderSource(ECSWorld *ecs, entt::entity entity) {
    auto &audio = ecs->GetComponent<c_AudioSource>(entity);

    ImGui::Text("Audio Source");
    ImGui::Separator();

    RenderOpenFileDialog("Audio Path##path", m_pathBuffer);

    if (ImGui::Button("Apply Audio Path", ImVec2(-1, 0))) {
        if (m_pathBuffer[0] != '\0') {
            audio.path = std::string(m_pathBuffer);
            audio.request = AudioRequest::STOP;
            m_pathBuffer[0] = '\0';
        }
    }

    if (ImGui::Button("Play"))
        audio.request = AudioRequest::PLAY;
    ImGui::SameLine();
    if (ImGui::Button("Stop"))
        audio.request = AudioRequest::STOP;

    ImGui::DragFloat("Volume", &audio.volume, 0.01f, 0.0f, 10.0f);
    ImGui::DragFloat("Pitch", &audio.pitch, 0.01f, 0.1f, 4.0f);
    ImGui::Checkbox("Loop", &audio.loop);
    ImGui::Checkbox("Spatial", &audio.spatical);
    ImGui::Checkbox("Play on Start", &audio.playOnStart);

    if (audio.spatical) {
        ImGui::DragFloat("Min Distance", &audio.minDistance, 0.1f, 0.0f, audio.maxDistance);
        ImGui::DragFloat("Max Distance", &audio.maxDistance, 0.1f, audio.minDistance, 1000.0f);
        ImGui::DragFloat("Rolloff", &audio.rolloff, 0.01f, 0.0f, 10.0f);
    }

    ImGui::Spacing();
}

void AudioPanel::RenderOpenFileDialog(const std::string &name, std::string &path) {
    auto &dialog = FileSelector::Instance();

    if (ImGui::Button(name.c_str())) {
        dialog.OpenFile();
    }

    if (dialog.Render())
        if (dialog.SelectedOpenFile())
            path = FilePath::AbsoluteToRelative(dialog.GetSelectedPath().generic_string());
}