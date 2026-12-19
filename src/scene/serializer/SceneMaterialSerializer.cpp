#include "SceneMaterialSerializer.h"
#include <string>
#include <glm/glm.hpp>
#include "core/logging/Logger.h"

namespace {
    DepthType ParseDepth(const std::string &value, const std::string &materialName) {
        if (value == "default")   return DepthType::DEPTH_DEFAULT;
        if (value == "read_only") return DepthType::DEPTH_READ_ONLY;
        if (value == "skybox")    return DepthType::DEPTH_SKYBOX;
        if (value == "none")      return DepthType::DEPTH_NONE;

        Logger::Log(LogLevel::ERROR, "Material '" + materialName + "': unknown depth '" + value + "', using 'default'");
        return DepthType::DEPTH_DEFAULT;
    }

    RasterType ParseCull(const std::string &value, const std::string &materialName) {
        if (value == "back")  return RasterType::RASTER_DEFAULT;
        if (value == "no_cull")  return RasterType::RASTER_NO_CULL;
        if (value == "cull_front") return RasterType::RASTER_CULL_FRONT;

        Logger::Log(LogLevel::ERROR, "Material '" + materialName + "': unknown cull '" + value + "', using 'back'");
        return RasterType::RASTER_DEFAULT;
    }

    BlendType ParseBlend(const std::string &value, const std::string &materialName) {
        if (value == "opaque")   return BlendType::BLEND_OPAQUE;
        if (value == "alpha")    return BlendType::BLEND_ALPHA;
        if (value == "additive") return BlendType::BLEND_ADDITIVE;

        Logger::Log(LogLevel::ERROR, "Material '" + materialName + "': unknown blend '" + value + "', using 'opaque'");
        return BlendType::BLEND_OPAQUE;
    }
}

json SceneMaterialSerializer::Serialize(const MaterialManager *materialManager) {
    json sceneData = json::array();
    auto materials = materialManager->GetMaterialsMap();

    for (auto &[name, mat] : materials) {
        if (name == "default" || name == "gray")
            continue;

        json matData;
        matData["name"] = name;
        if (mat->IsUsingColor()) {
            matData["type"]  = "color";
            matData["color"] = {mat->GetColor().x, mat->GetColor().y, mat->GetColor().z};
        } else {
            matData["type"]  = "texture";

            json texturesData = json::array();
            for (auto &tex : mat->GetTextures()) {
                json texData;
                texData["type"] = tex.type;
                texData["path"] = tex.path;
                texturesData.push_back(texData);
            }

            matData["textures"] = texturesData;
        }

        const auto &params = mat.get()->GetParams();

        if      (params.depthType == DepthType::DEPTH_DEFAULT)   matData["depth"] = "default";
        else if (params.depthType == DepthType::DEPTH_READ_ONLY) matData["depth"] = "read_only";
        else if (params.depthType == DepthType::DEPTH_SKYBOX)    matData["depth"] = "skybox";
        else if (params.depthType == DepthType::DEPTH_NONE)      matData["depth"] = "none";

        if      (params.rasterType == RasterType::RASTER_NO_CULL)    matData["cull"] = "no_cull";
        else if (params.rasterType == RasterType::RASTER_CULL_FRONT) matData["cull"] = "cull_front";
        else if (params.rasterType == RasterType::RASTER_DEFAULT)    matData["cull"] = "back";

        if      (params.blendType == BlendType::BLEND_ALPHA)    matData["blend"] = "alpha";
        else if (params.blendType == BlendType::BLEND_ADDITIVE) matData["blend"] = "additive";
        else if (params.blendType == BlendType::BLEND_OPAQUE)   matData["blend"] = "opaque";

        sceneData.push_back(matData);
    }

    return sceneData;
}

void SceneMaterialSerializer::Deserialize(MaterialManager *materialManager, const json &data) {
    try {
        for (auto &matData : data) {
            std::string name = matData["name"];
            std::string type = matData["type"];

            if (materialManager->HasMaterial(name))
                continue;

            if (type == "color") {
                glm::vec3 color = {matData["color"][0], matData["color"][1], matData["color"][2]};
                materialManager->CreateColorMaterial(name, color);
            } else if (type == "texture") {
                std::string diffusePath;
                std::string normalPath;
                std::string specularPath;
                std::string heightPath;

                for (auto &tex: matData["textures"]) {
                    if (tex["type"] == "texture_diffuse")
                        diffusePath = tex["path"];
                    if (tex["type"] == "texture_normal")
                        normalPath = tex["path"];
                    if (tex["type"] == "texture_specular")
                        specularPath = tex["path"];
                    if (tex["type"] == "texture_height")
                        heightPath = tex["path"];
                }

                const auto &mat = materialManager->CreateTextureMaterial(
                    name,
                    diffusePath,
                    specularPath,
                    normalPath,
                    heightPath
                );

                if (mat) {
                    RenderParams params{};
                    if (matData.contains("depth")) params.depthType  = ParseDepth(matData["depth"], name);
                    if (matData.contains("cull"))  params.rasterType = ParseCull(matData["cull"],   name);
                    if (matData.contains("blend")) params.blendType  = ParseBlend(matData["blend"], name);
                    mat.get()->SetRenderParams(params);
                }
                else {
                    Logger::Log(LogLevel::ERROR, "Unable to derealize material");
                }
            }
        }
    } catch (const std::exception &e) {
        Logger::Log(LogLevel::ERROR, e.what());
    }
}