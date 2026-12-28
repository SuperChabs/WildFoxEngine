#include "EngineCommandHandler.h"
#include <entt/entt.hpp>
#include <glm/glm.hpp>
#include <string>
#include "../rendering/Light.h"
#include "ECS/components/Audio.h"
#include "ECS/components/Camera.h"
#include "ECS/components/Icon.h"
#include "ECS/components/Light.h"
#include "ECS/components/Physics.h"
#include "ECS/components/Rendering.h"
#include "ECS/components/Transform.h"
#include "ECS/components/UI.h"
#include "core/CommandManager.h"
#include "core/logging/Logger.h"

EditorCommandHandler::EditorCommandHandler(ModuleManager *mm) : m_moduleManger(mm) {
    m_sceneModule = m_moduleManger->GetModule<SceneModule>();
    m_ecsModule = m_moduleManger->GetModule<ECSModule>();
    m_resModule = m_moduleManger->GetModule<ResourceModule>();
}

void EditorCommandHandler::RegisterAllCommands() {
    RegisterObjectCommands();
    RegisterLightCommands();
    RegisterSceneCommands();
}

void EditorCommandHandler::RegisterObjectCommands() const {
    CommandManager::RegisterCommand("onCreateBoxHitbox",
        [this](const CommandArgs &) {
            auto *ecs = m_ecsModule->GetECS();
            const auto entity = ecs->CreateEntity("Box Hitbox");

            ecs->AddComponent<c_Transform>(entity,
                glm::vec3(0), glm::vec3(0), glm::vec3(1));

            const std::vector<glm::vec3> cubeVertices = {
                {-0.5f, -0.5f, -0.5f},
                { 0.5f, -0.5f, -0.5f},
                { 0.5f,  0.5f, -0.5f},
                {-0.5f,  0.5f, -0.5f},
                {-0.5f, -0.5f,  0.5f},
                { 0.5f, -0.5f,  0.5f},
                { 0.5f,  0.5f,  0.5f},
                {-0.5f,  0.5f,  0.5f}
            };

            c_Collider collider;
            collider.shape = ConvexHull{};
            collider.isTrigger = true;

            if (!collider.GenerateConvexHull(cubeVertices, static_cast<int>(cubeVertices.size()))) {
                Logger::Log(LogLevel::ERROR, "Failed to generate convex hull for box hitbox");
                ecs->DestroyEntity(entity);
                return;
            }

            ecs->AddComponent<c_Collider>(entity, collider);

            c_RigidBody rb;
            rb.m_invMass = 0.0f;
            ecs->AddComponent<c_RigidBody>(entity, rb);

            Logger::Log(LogLevel::INFO, "Convex box hitbox entity created");
        });

    auto capitalizeFirst = [](std::string s) {
        if (!s.empty())
            s[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[0])));

        return s;
    };

    const std::vector<std::string> kFigures = {"cube", "sphere", "plane", "cone", "cylinder", "torus"};
    for (const auto &f : kFigures) {
        auto commandName = capitalizeFirst(f);

        CommandManager::RegisterCommand("onCreate" + commandName,
            [this, f, commandName](const CommandArgs &) {
            m_resModule->GetModelManager()->Load(
                "assets/objects/shapes/" + f + "/" + f + ".obj",
                m_ecsModule->GetECS(), true);

            Logger::Log(LogLevel::INFO, commandName + " entity created");
        });
    }

    CommandManager::RegisterCommand("onCreateAudioSource", [this](const CommandArgs &) {
        auto *ecs = m_ecsModule->GetECS();
        const auto entity = ecs->CreateEntity("Audio Source");

        ecs->AddComponent<c_Transform>(entity, glm::vec3{0.0f, 0.0f, 0.0f});
        ecs->AddComponent<c_AudioSource>(entity);
        ecs->AddComponent<c_Icon>(entity, "assets/textures/icons/dinamik.png", 0.3f);

        Logger::Log(LogLevel::INFO, "AudioSource created");
    });

    CommandManager::RegisterCommand("onLoadModel", [this](const CommandArgs &args) {
        Logger::Log(LogLevel::INFO, "=== onLoadModel command called ===");

        if (args.empty()) {
            Logger::Log(LogLevel::ERROR, "onLoadModel requires filepath argument");
            return;
        }

        const auto filepath = std::get<std::string>(args[0]);
        Logger::Log(LogLevel::INFO, "Filepath: " + filepath);

        if (!m_resModule->GetModelManager()) {
            Logger::Log(LogLevel::ERROR, "ModelManager is NULL!");
            return;
        }

        if (!m_ecsModule->GetECS()) {
            Logger::Log(LogLevel::ERROR, "ECSWorld is NULL!");
            return;
        }

        Logger::Log(LogLevel::INFO, "Calling LoadWithECS...");
        auto entity = m_resModule->GetModelManager()->Load(
            filepath, m_ecsModule->GetECS());

        if (entity == entt::null) {
            Logger::Log(LogLevel::ERROR, "Failed to load model: " + filepath);
            return;
        }

        Logger::Log(LogLevel::INFO,"Total entities in world: " + std::to_string(m_ecsModule->GetECS()->GetEntityCount()));
        Logger::Log(LogLevel::INFO, "=== onLoadModel command complete ===\n");
    });

    CommandManager::RegisterCommand("onCreateCamera", [this](const CommandArgs &) {
        auto *ecs = m_ecsModule->GetECS();
        const auto newCam = ecs->CreateCamera("Camera", false);
        const auto view = ecs->GetRegistry().view<c_Camera> ();

        if (view.size() == 1)
            ecs->GetComponent<c_Camera>(newCam).isMainCamera = true;

        Logger::Log(LogLevel::INFO, "New camera created and assigned as main if needed");
    });

    CommandManager::RegisterCommand("onCreateUIRect",
        [this](const CommandArgs &args) {
            auto *world = m_ecsModule->GetECS();

            const auto newRect = world->CreateEntity("UI Rect");

            world->AddComponent<c_Visibility>(newRect, true);
            world->AddComponent<c_UIRect>(newRect);
            world->AddComponent<c_UITransform>(newRect);
        }
    );
}

void EditorCommandHandler::RegisterLightCommands() const {
    CommandManager::RegisterCommand("onCreateDirectionalLight",
        [this](const CommandArgs &) {
            const auto &ecs = m_ecsModule->GetECS();

            const auto entity = ecs->CreateEntity("Directional Light");
            ecs->AddComponent<c_Transform>(entity, glm::vec3(0, 10, 0), glm::vec3(45, 0, 0), glm::vec3(1));
            ecs->AddComponent<c_Light>(entity, LightType::DIRECTIONAL);
            ecs->AddComponent<c_Visibility>(entity, true);
            ecs->AddComponent<c_Icon>(entity, "assets/textures/icons/light_directional.png", 0.3f);

            Logger::Log(LogLevel::INFO, "Directional light created with icon");
        });

    CommandManager::RegisterCommand("onCreatePointLight",
        [this](const CommandArgs &) {
            const auto &ecs = m_ecsModule->GetECS();

            const auto entity = ecs->CreateEntity("Point Light");
            ecs->AddComponent<c_Transform>(entity, glm::vec3(0, 5, 0), glm::vec3(0), glm::vec3(1));
            ecs->AddComponent<c_Light>(entity, LightType::POINT);
            ecs->AddComponent<c_Visibility>(entity, true);
            ecs->AddComponent<c_Icon>(entity, "assets/textures/icons/light_point.png", 0.4f);

            Logger::Log(LogLevel::INFO, "Point light created with icon");
        });

    CommandManager::RegisterCommand("onCreateSpotLight",
        [this](const CommandArgs &) {
            const auto &ecs = m_ecsModule->GetECS();

            const auto entity = ecs->CreateEntity("Spot Light");
            ecs->AddComponent<c_Transform>(entity, glm::vec3(0, 5, 0), glm::vec3(45, 0, 0), glm::vec3(1));
            ecs->AddComponent<c_Light>(entity, LightType::SPOT);
            ecs->AddComponent<c_Visibility>(entity, true);
            ecs->AddComponent<c_Icon>(entity, "assets/textures/icons/light_spot.png", 0.35f);

            Logger::Log(LogLevel::INFO, "Spot light created with icon");
        });
}

void EditorCommandHandler::RegisterSceneCommands() const {
    CommandManager::RegisterCommand("onSaveScene",
        [this](const CommandArgs &args) {
            std::string filename = "scene.json";

            if (!args.empty()) {
                try {
                    filename = std::get<std::string>(args[0]);
                } catch (...) {
                    Logger::Log(LogLevel::WARNING, "Invalid filename argument, using default");
                }
            }

            if (filename.find(".json") == std::string::npos)
                filename += ".json";

            bool success = m_sceneModule->GetSceneSerializer()->SaveScene( filename, m_resModule->GetMaterialManager());

            if (success)
                Logger::Log(LogLevel::INFO, "Scene saved successfully: " + filename);
            else
                Logger::Log(LogLevel::ERROR, "Failed to save scene: " + filename);
        });

    CommandManager::RegisterCommand("onLoadScene",
        [this](const CommandArgs &args) {
            std::string filename = "scene.json";

            if (!args.empty()) {
                try {
                    filename = std::get<std::string>(args[0]);
                } catch (...) {
                    Logger::Log(LogLevel::WARNING,
                                "Invalid filename argument, using default");
                }
            }

            if (filename.find(".json") == std::string::npos)
                filename += ".json";

            CommandManager::ExecuteCommand("onModelManagerCacheCleaning", args);

            bool success = m_sceneModule->GetSceneSerializer()->LoadScene(
                filename,
                m_resModule->GetMaterialManager(),
                m_resModule->GetModelManager()
            );

            if (success) {
                Logger::Log(LogLevel::INFO, "Scene loaded successfully: " + filename);

                std::filesystem::path scenePath =
                        std::filesystem::path(
                            m_sceneModule->GetSceneSerializer()->GetSavesDirectory()) /
                        std::filesystem::path(filename).stem();

                m_sceneModule->GetSceneManager()->SetCurrentScenePath(scenePath.string());
            } else {
                Logger::Log(LogLevel::ERROR, "Failed to load scene: " + filename);
            }
        });

    CommandManager::RegisterCommand("onQuickSave",
        [](const CommandArgs &) {
            CommandManager::ExecuteCommand("onSaveScene", { std::string("quicksave.json") });
        });

    CommandManager::RegisterCommand("onQuickLoad",
        [](const CommandArgs &) {
            CommandManager::ExecuteCommand("onLoadScene", { std::string("quicksave.json") });
        });

    CommandManager::RegisterCommand("onNewScene",
        [this](const CommandArgs &) {
            m_ecsModule->GetECS()->Clear();

            Logger::Log(LogLevel::INFO, "New scene created");
        });

    CommandManager::RegisterCommand("onListScenes",
        [this](const CommandArgs &) {
            if (const auto scenes = m_sceneModule->GetSceneSerializer()->GetAvailableScenes(); scenes.empty()) {
                Logger::Log(LogLevel::INFO, "No saved scenes found");
            } else {
                Logger::Log(LogLevel::INFO, "Available scenes (" + std::to_string(scenes.size()) + "):");

                for (const auto &scene: scenes)
                    Logger::Log(LogLevel::INFO, "  - " + scene);
            }
        });
}