#pragma once

#include <string>
#include <memory>
#include <vector>

#include <entt/entt.hpp>

#include "resource/model/Model.h"
#include "resource/model/ModelLoader.h"
#include "resource/material/MaterialManager.h"

#include "ECS/World.h"

class ModelManager {
    std::unordered_map<std::string, std::shared_ptr<Model>> loadedModels;

    MaterialManager *m_materialManager;

public:
    explicit ModelManager(MaterialManager *materialManager);
    ~ModelManager();

    entt::entity Load(const std::string &filepath, ECSWorld *world, bool isBaseShape = false);
    void Unload(const std::string &filepath);

    std::shared_ptr<Model> Get(const std::string &filepath);

    void CleanupUnused();

    void UnloadAll();

    bool IsLoaded(const std::string &filepath) const { return loadedModels.contains(filepath); }
    size_t GetLoadedCount() const { return loadedModels.size(); }

    std::vector<std::string> GetLoadedModelNames() const {
        std::vector<std::string> names;
        names.reserve(loadedModels.size());
        for (const auto &name: loadedModels | std::views::keys)
            names.push_back(name);
        return names;
    }
};