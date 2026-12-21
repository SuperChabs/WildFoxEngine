#include "MaterialConfigLoader.h"

#include <fstream>

#include "core/FilePath.h"
#include "core/logging/Logger.h"

const std::vector<MaterialConfig> &MaterialConfigLoader::LoadMaterialConfigs(const std::string &path) {
    materialConfigs.clear();

    const auto fullPath = FilePath::RelativeToAbsolute(path);
    std::ifstream f(fullPath);
    if (!f.is_open()) {
        Logger::Log(LogLevel::ERROR, LogCategory::RENDERING, "Failed to open material JSON file: " + path);
        return materialConfigs;
    }

    try {
        json data = json::parse(f);

        if (!data.contains("material")) {
            Logger::Log(LogLevel::WARNING, LogCategory::RENDERING, "No 'material' array in config file");
            return materialConfigs;
        }

        for (auto &m : data["material"]) {
            MaterialConfig config;

            if (m.contains("name"))
                config.name = m["name"];
            else
                continue;

            if (m.contains("type"))
                config.type = m["type"];
            else
                config.type = "color";

            if (m.contains("color"))    config.color        = ParseColor(m["color"]);
            if (m.contains("diffuse"))  config.diffusePath  = m["diffuse"];
            if (m.contains("specular")) config.specularPath = m["specular"];
            if (m.contains("normal"))   config.normalPath   = m["normal"];
            if (m.contains("height"))   config.heightPath   = m["height"];
            if (m.contains("shader"))   config.shaderName   = m["shader"];

            if (m.contains("depth")) config.params.depthType  = ParseDepth(m["depth"], config.name);
            if (m.contains("cull"))  config.params.rasterType = ParseCull(m["cull"],   config.name);
            if (m.contains("blend")) config.params.blendType  = ParseBlend(m["blend"], config.name);

            materialConfigs.push_back(config);

            Logger::Log(LogLevel::INFO, "Loaded material config: " + config.name + " (type: " + config.type + ")");
        }
    } catch (const json::parse_error &e) {
        Logger::Log(LogLevel::ERROR, "JSON parse error in materials: " + std::string(e.what()));
    } catch (const json::type_error &e) {
        Logger::Log(LogLevel::ERROR, "JSON type error in materials: " + std::string(e.what()));
    }

    return materialConfigs;
}

glm::vec3 MaterialConfigLoader::ParseColor(const json &colorArray) {
    if (!colorArray.is_array()) {
        Logger::Log(LogLevel::WARNING, "Color is not an array, using default white");
        return glm::vec3(1.0f, 1.0f, 1.0f);
    }

    if (colorArray.size() < 3) {
        Logger::Log(LogLevel::WARNING, "Color array has less than 3 elements, using default white");
        return glm::vec3(1.0f, 1.0f, 1.0f);
    }

    try {
        float r = colorArray[0].get<float>();
        float g = colorArray[1].get<float>();
        float b = colorArray[2].get<float>();

        r = std::clamp(r, 0.0f, 1.0f);
        g = std::clamp(g, 0.0f, 1.0f);
        b = std::clamp(b, 0.0f, 1.0f);

        return glm::vec3(r, g, b);
    } catch (const json::type_error &e) {
        Logger::Log(LogLevel::ERROR, LogCategory::RENDERING,
                    "Color parsing error: " + std::string(e.what()));
        return glm::vec3(1.0f, 1.0f, 1.0f);
    }
}

DepthType MaterialConfigLoader::ParseDepth(const std::string &value, const std::string &materialName) {
    if (value == "default")   return DepthType::DEPTH_DEFAULT;
    if (value == "read_only") return DepthType::DEPTH_READ_ONLY;
    if (value == "none")      return DepthType::DEPTH_NONE;

    Logger::Log(LogLevel::ERROR, "Material '" + materialName + "': unknown depth '" + value + "', using 'default'");
    return DepthType::DEPTH_DEFAULT;
}

RasterType MaterialConfigLoader::ParseCull(const std::string &value, const std::string &materialName) {
    if (value == "back")  return RasterType::RASTER_DEFAULT;
    if (value == "none")  return RasterType::RASTER_NO_CULL;
    if (value == "front") return RasterType::RASTER_CULL_FRONT;

    Logger::Log(LogLevel::ERROR, "Material '" + materialName + "': unknown cull '" + value + "', using 'back'");
    return RasterType::RASTER_DEFAULT;
}

BlendType MaterialConfigLoader::ParseBlend(const std::string &value, const std::string &materialName) {
    if (value == "opaque")   return BlendType::BLEND_OPAQUE;
    if (value == "alpha")    return BlendType::BLEND_ALPHA;
    if (value == "additive") return BlendType::BLEND_ADDITIVE;

    Logger::Log(LogLevel::ERROR, "Material '" + materialName + "': unknown blend '" + value + "', using 'opaque'");
    return BlendType::BLEND_OPAQUE;
}
