#pragma once

#include <string>
#include <memory>
#include <vector>

#include <unordered_map>
#include <glm/glm.hpp>

#include "resource/material/Material.h"
#include "resource/material/MaterialConfigLoader.h"
#include "resource/texture/TextureManager.h"

class MaterialManager {
    std::unordered_map<std::string, std::shared_ptr<Material>> m_materials;

    TextureManager *m_textureManager;
    ShaderManager  *m_shaderManager;

    MaterialConfigLoader m_configLoader;

    constexpr static auto RUNTIME_PATH         = "../assets/";
    constexpr static auto SOURCE_PATH          = "../assets/";
    constexpr static auto MATERIAL_CONFIG_PATH = "../assets/configs/materials.json";

public:
    explicit MaterialManager(TextureManager *tm, ShaderManager *sm);

    void LoadMaterialConfigs();

    std::shared_ptr<Material> CreateColorMaterial(const std::string &name, const glm::vec3 &color);

    std::shared_ptr<Material> CreateTextureMaterial(const std::string &name,
                                                    const std::string &diffusePath,
                                                    const std::string &specularPath = "",
                                                    const std::string &normalPath   = "",
                                                    const std::string &heightPath   = "");

    void AddMaterial(const std::shared_ptr<Material> &material);

    void RemoveMaterial(const std::string &name);

    void ClearMaterials();

    bool HasMaterial(const std::string &name) const { return m_materials.contains(name); }

    size_t GetMaterialsCount() const { return m_materials.size(); }

    std::shared_ptr<Material> GetMaterial(const std::string &name);

    std::vector<std::string> GetMaterialNames() const;

    const std::unordered_map<std::string, std::shared_ptr<Material>> &GetMaterialsMap() const { return m_materials; }

private:
    void CreateDefaultMaterials();

    void RegisterCommands();
};