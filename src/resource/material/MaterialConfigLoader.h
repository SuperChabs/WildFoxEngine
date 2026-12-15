#pragma once

#include <string>
#include <vector>

#include <glm/glm.hpp>
#include <nlohmann/json.hpp>

#include "rendering/core/RenderStates.h"
#include "resource/texture/TextureManager.h"

using json = nlohmann::json;

struct MaterialConfig {
    std::string name       = "";
    std::string shaderName = "";
    std::string type       = "";

    std::string diffusePath  = "";
    std::string specularPath = "";
    std::string normalPath   = "";
    std::string heightPath   = "";

    glm::vec3 color{1.0f};

    RenderParams params{};
};

class MaterialConfigLoader {
    std::vector<MaterialConfig> materialConfigs;

public:
    const std::vector<MaterialConfig> &LoadMaterialConfigs(TextureManager &textureManager, const std::string &path);

    const std::vector<MaterialConfig> &GetConfigs() const { return materialConfigs; }

private:
    static glm::vec3  ParseColor(const json &colorArray);
    static DepthType  ParseDepth(const std::string &value, const std::string &materialName);
    static RasterType ParseCull(const std::string &value,  const std::string &materialName);
    static BlendType  ParseBlend(const std::string &value, const std::string &materialName);
};