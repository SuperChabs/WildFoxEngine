#include "MaterialManager.h"

#include <variant>

#include "rendering/MeshData.h"
#include "core/logging/Logger.h"
#include "core/CommandManager.h"

MaterialManager::MaterialManager(TextureManager *tm, ShaderManager *sm)
    : m_textureManager(tm), m_shaderManager(sm) {
    CreateDefaultMaterials();
    RegisterCommands();
}

void MaterialManager::LoadMaterialConfigs() {
    const std::vector<MaterialConfig> &configs =
        m_configLoader.LoadMaterialConfigs(MATERIAL_CONFIG_PATH);

    for (const auto &config : configs) {
        if (m_materials.contains(config.name)) {
            Logger::Log(LogLevel::WARNING, LogCategory::RENDERING, "Material already loaded, skipping: " + config.name);
            continue;
        }

        Material *mat = nullptr;

        if (config.type == "color") {
            mat = CreateColorMaterial(config.name, config.color).get();
        } else if (config.type == "texture") {
            const auto withRoot = [](const std::string &path) {
                return path.empty() ? path : RUNTIME_PATH + path;
            };

            mat = CreateTextureMaterial(config.name, withRoot(config.diffusePath),
                                                     withRoot(config.specularPath),
                                                     withRoot(config.normalPath),
                                                     withRoot(config.heightPath)).get();
        }

        if (mat != nullptr) {
            mat->SetRenderParams(config.params);

            if (!config.shaderName.empty()) {
                if (ShaderObj *shader = m_shaderManager->GetShader(config.shaderName))
                    mat->SetShaderObj(*shader);
                else
                    Logger::Log(LogLevel::ERROR, "Material '" + config.name + "': shader '" + config.shaderName +
                                                 "' not found, using default");
            }
        }
    }
}

std::shared_ptr<Material> MaterialManager::CreateColorMaterial(const std::string &name, const glm::vec3 &color) {
    if (m_materials.contains(name)) {
        Logger::Log(LogLevel::WARNING, "Color material with name '" + name + "' already exists");
        return m_materials[name];
    }

    auto material = std::make_shared<Material>(color, name);
    if (!material) {
        Logger::Log(LogLevel::ERROR, "Unable to create color material: " + name);
        return nullptr;
    }

    m_materials[name] = material;
    Logger::Log(LogLevel::INFO, "Created color material: " + name);
    return material;
}

std::shared_ptr<Material> MaterialManager::CreateTextureMaterial(const std::string &name,
                                                                 const std::string &diffusePath,
                                                                 const std::string &specularPath,
                                                                 const std::string &normalPath,
                                                                 const std::string &heightPath) {
    if (m_materials.contains(name)) {
        Logger::Log(LogLevel::WARNING, "Material with name '" + name + "' already exists");
        return m_materials[name];
    }

    std::vector<Texture> textures;

    if (!diffusePath.empty()) {
        unsigned int diffuseMap = m_textureManager->LoadTexture(diffusePath);
        if (diffuseMap != 0) {
            const Texture diff
            {
                .id = diffuseMap,
                .type = "texture_diffuse",
                .path = diffusePath
            };
            textures.push_back(diff);
        }
    }
    else {
        Logger::Log(LogLevel::ERROR, "No diffuse map found!");
    }

    if (!specularPath.empty()) {
        unsigned int specularMap = m_textureManager->LoadTexture(specularPath);
        if (specularMap != 0) {
            const Texture spec
            {
                .id = specularMap,
                .type = "texture_specular",
                .path = specularPath
            };
            textures.push_back(spec);
        }
    }

    if (!normalPath.empty()) {
        unsigned int normalMap = m_textureManager->LoadTexture(normalPath);
        if (normalMap != 0) {
            const Texture norm
            {
                .id = normalMap,
                .type = "texture_normal",
                .path = normalPath
            };
            textures.push_back(norm);
        }
    }

    if (!heightPath.empty()) {
        unsigned int heightMap = m_textureManager->LoadTexture(heightPath);
        if (heightMap != 0) {
            const Texture height
            {
                .id = heightMap,
                .type = "texture_height",
                .path = heightPath
            };
            textures.push_back(height);
        }
    }

    auto material = std::make_shared<Material>(textures, name);
    if (!material) {
        Logger::Log(LogLevel::ERROR, "Unable to create texture material: " + name);
        return nullptr;
    }

    m_materials[name] = material;
    Logger::Log(LogLevel::INFO, "Created texture material: " + name);
    return material;
}

void MaterialManager::AddMaterial(const std::shared_ptr<Material> &material) {
    if (material)
        m_materials[material->GetName()] = material;
    else
        Logger::Log(LogLevel::ERROR, "Unable to add defect material");
}

std::shared_ptr<Material> MaterialManager::GetMaterial(const std::string &name) {
    auto it = m_materials.find(name);
    if (it != m_materials.end())
        return it->second;

    Logger::Log(LogLevel::WARNING, "Material '" + name + "' not found");
    return m_materials["default"];
}

void MaterialManager::RemoveMaterial(const std::string &name) {
    if (!m_materials.contains(name)) {
        Logger::Log(LogLevel::WARNING, "Unable to delete - material not found: '" + name + "'");
        return;
    }

    if (name == "default") {
        Logger::Log(LogLevel::WARNING, "Unable to delete default material");
        return;
    }

    m_materials.erase(name);
    Logger::Log(LogLevel::INFO, "Material '" + name + "' was deleted");
}

void MaterialManager::ClearMaterials() {
    auto defaultMat = m_materials["default"];
    m_materials.clear();
    m_materials["default"] = defaultMat;
    Logger::Log(LogLevel::INFO, "All materials were cleared");
}

std::vector<std::string> MaterialManager::GetMaterialNames() const {
    std::vector<std::string> names;
    for (const auto &name: m_materials | std::views::keys)
        names.push_back(name);
    return names;
}

void MaterialManager::CreateDefaultMaterials() {
    auto defaultMat = std::make_shared<Material>(glm::vec3(1.0f, 1.0f, 1.0f), "default");

    m_materials["default"] = defaultMat;
    m_materials["gray"] = std::make_shared<Material>(glm::vec3(0.5f, 0.5f, 0.5f), "gray");

    Logger::Log(LogLevel::INFO, LogCategory::RENDERING, "Default materials created");
}

void MaterialManager::RegisterCommands() {
    CommandManager::RegisterCommand("onCreateMaterial",
        [this](const CommandArgs &args) {
            const auto &name         = std::get<std::string>(args[0]);
            const auto &diffusePath  = std::get<std::string>(args[1]);
            const auto &specularPath = std::get<std::string>(args[2]);
            const auto &normalPath   = std::get<std::string>(args[3]);
            const auto &heightPath   = std::get<std::string>(args[4]);

            CreateTextureMaterial(name, diffusePath, specularPath, normalPath, heightPath);

            Logger::Log(LogLevel::INFO, "New material was created. Paths to textures: ");
        }
    );
}
