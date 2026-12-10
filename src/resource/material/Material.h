#pragma once

#include <string>
#include <vector>
#include <glm/glm.hpp>

#include "rendering/MeshData.h"
#include "resource/shader/ShaderManager.h"

class Material {
    std::string name;
    std::string type;
    std::vector<Texture> textures;
    glm::vec3 color;
    bool useColor = false;

public:
    Material(const std::vector<Texture> &textures, const std::string &materialName = "unnamed");

    Material(const glm::vec3 &solidColor, const std::string &materialName = "unnamed");

    Material &operator=(const Material &other);

    void Bind(ShaderManager &shaderManager, const std::string &shaderName) const;

    void Unbind() const;

    void SetColor(glm::vec3 newColor);

    void SetTextures(std::vector<Texture> newTextures);

    void SetColorUsing(bool newUsing);

    void SetName(const std::string &newName);

    void SetType(const std::string &newType);


    const std::vector<Texture> &GetTextures() const;

    size_t GetTextureCount() const;

    glm::vec3 GetColor() const;

    bool IsUsingColor() const;

    const std::string &GetName() const;

    const std::string &GetType() const;
};