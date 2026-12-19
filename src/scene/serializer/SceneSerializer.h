#pragma once

#include <string>

#include <nlohmann/json.hpp>

#include "ECS/World.h"
#include "resource/material/MaterialManager.h"
#include "resource/model/ModelManager.h"

#include "scene/serializer/SceneFileHandler.h"
#include "scene/serializer/SerializerRegistry.h"
#include "scene/serializer/SceneMaterialSerializer.h"

using json = nlohmann::json;

class SceneSerializer {
    ECSWorld *world;
    SceneFileHandler fileHandler;
    SerializerRegistry registry;
    SceneMaterialSerializer m_material;

public:
    explicit SceneSerializer(ECSWorld *w);

    bool SaveScene(const std::string &filename, const MaterialManager *materialManager, bool pretty = true);
    bool LoadScene(const std::string &filename, MaterialManager *materialManager, ModelManager *modelManager);
    void DeleteScene(const std::string &filename) const;

    std::vector<std::string> GetAvailableScenes() const { return fileHandler.GetAvailableScenes(); }
    std::string GetSavesDirectory() const { return fileHandler.GetSavesDirectory(); }

    void SetSavesDirectory(const std::string &directory) { fileHandler.SetSavesDirectory(directory); }

private:
    static void SerializeHierarchyParent(ECSWorld *w, entt::entity entity, json &entityData);

    int DeserializeEntities(const json &sceneData, ModelManager *modelManager, MaterialManager *materialManager,
                            std::unordered_map<uint64_t, entt::entity> &createdEntities);

    void SetupHierarchies(const json &sceneData, std::unordered_map<uint64_t, entt::entity> &createdEntities);

    static bool IsModelChild(ECSWorld *w, entt::entity entity);
};