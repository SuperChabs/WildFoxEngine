#include "ModelManager.h"

#include "core/logging/Logger.h"
#include "core/CommandManager.h"

ModelManager::ModelManager(MaterialManager *materialManager) : m_materialManager(materialManager) {
    CommandManager::RegisterCommand("onModelManagerCacheCleaning",
        [this](const CommandArgs &) {
            UnloadAll();
        });
}

ModelManager::~ModelManager() {
    UnloadAll();
}

entt::entity ModelManager::Load(const std::string &filepath, ECSWorld *world, const bool isBaseShape) {
    if (!m_materialManager) {
        Logger::Log(LogLevel::ERROR, "MaterialManager is NULL");
        return entt::null;
    }

    std::string fullPath = assetsPath + filepath;

    Model *rawModel = nullptr;
    if (const auto it = loadedModels.find(filepath); it == loadedModels.end()) {
        rawModel = ModelLoader::LoadModelFromFile(fullPath, *m_materialManager);

        if (!rawModel) {
            Logger::Log(LogLevel::ERROR, "Failed to load model: " + filepath);
            return entt::null;
        }

        const std::shared_ptr<Model> model(rawModel);
        loadedModels[filepath] = model;

        Logger::Log(LogLevel::INFO, "Model cached: " + filepath + " (total models: "
            + std::to_string(loadedModels.size()) + ")");
    }
    else {
        Logger::Log(LogLevel::INFO, "Model already loaded (from cache): " + filepath);

        rawModel = it->second.get();
    }

    entt::entity rootEntity = entt::null;
    ModelLoader::CreateEntityFromModel(world, rawModel, rootEntity, isBaseShape);

    return rootEntity;
}

std::shared_ptr<Model> ModelManager::Get(const std::string &filepath) {
    auto it = loadedModels.find(filepath);
    if (it != loadedModels.end())
        return it->second;

    Logger::Log(LogLevel::WARNING,"Model not loaded: " + filepath);
    return nullptr;
}

void ModelManager::Unload(const std::string &filepath) {
    auto it = loadedModels.find(filepath);
    if (it != loadedModels.end()) {
        Logger::Log(LogLevel::INFO, "Model unloaded: " + filepath + " (use_count before erase: " +
            std::to_string(it->second.use_count()) + ")");
        loadedModels.erase(it);
    }
}

void ModelManager::CleanupUnused() {
    auto it = loadedModels.begin();
    int removed = 0;

    while (it != loadedModels.end()) {
        if (it->second.use_count() == 1) {
            Logger::Log(LogLevel::DEBUG, "Cleaning unused model: " + it->first);
            it = loadedModels.erase(it);
            removed++;
        } else {
            ++it;
        }
    }

    if (removed > 0)
        Logger::Log(LogLevel::INFO, "Cleaned " + std::to_string(removed) + " unused models (remaining: " +
            std::to_string(loadedModels.size()) + ")");
}

void ModelManager::UnloadAll() {
    if (!loadedModels.empty()) {
        Logger::Log(LogLevel::INFO, "Unloading all models (" + std::to_string(loadedModels.size()) + ")");
        loadedModels.clear();
    }
}