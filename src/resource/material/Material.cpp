#include "Material.h"

#include <glad/glad.h>

#include <utility>

#include "core/CommandManager.h"
#include "core/logging/Logger.h"

Material::Material(const std::vector<Texture> &textures, std::string materialName)
    : m_textures(textures), m_name(std::move(materialName)), m_type("texture"), m_color(1.0f, 1.0f, 1.0f) {
    if (textures.empty()) {
        m_useColor = true;
        m_color = glm::vec3(1.0f, 1.0f, 1.0f);
        Logger::Log(LogLevel::WARNING, "Material '" + m_name + "' created with white color (no textures)");
    } else {
        m_useColor = false;
        Logger::Log(LogLevel::INFO,
                    "Material '" + m_name + "' created with " + std::to_string(textures.size()) + " textures");
    }

    CommandManager::RegisterCommand("uiSetHeightScale", [this](const CommandArgs &args) {
        const auto *newScale = GetArg<float>(args, 0, "uiSetHeightScale");
        m_heightScale = *newScale;
    });
}

Material::Material(const glm::vec3 &solidColor, std::string materialName)
    : m_name(std::move(materialName)), m_type("color"), m_color(solidColor), m_useColor(true) {
    Logger::Log(LogLevel::INFO,
                "Material '" + m_name + "' created with color: " +
                std::to_string(m_color.x) + ", " +
                std::to_string(m_color.y) + ", " +
                std::to_string(m_color.z));
}

Material &Material::operator=(const Material &rhs) {
    if (this == &rhs)
        return *this;

    m_name     = rhs.m_name;
    m_type     = rhs.m_type;
    m_color    = rhs.m_color;
    m_textures = rhs.m_textures;
    m_useColor = rhs.m_useColor;
    m_shader   = rhs.m_shader;
    m_params   = rhs.m_params;

    return *this;
}

void Material::Bind(ShaderManager &shaderManager, ShaderObj *shader) const {
    shaderManager.Bind(shader);

    shader->SetBool("useColor", m_useColor);
    shader->SetBool("useNormal", false);
    shader->SetBool("useHeight", false);

    if (m_useColor) {
        shader->SetVec3("material.color", m_color);
    } else {
        unsigned int diffuseNr = 1;
        unsigned int specularNr = 1;
        unsigned int normalNr = 1;
        unsigned int heightNr = 1;

        for (int i = 0; i < m_textures.size(); i++) {
            glActiveTexture(GL_TEXTURE0 + i);

            std::string number;
            std::string texType = m_textures[i].type;

            if      (texType == "texture_diffuse")  number = std::to_string(diffuseNr++);
            else if (texType == "texture_specular") number = std::to_string(specularNr++);

            else if (texType == "texture_height") {
                number = std::to_string(heightNr++);
                shader->SetBool("useHeight", true);
                shader->SetFloat("heightScale", m_heightScale);
            }

            else if (texType == "texture_normal") {
                number = std::to_string(normalNr++);
                shader->SetBool("useNormal", true);
            }


            std::string uniformName = "material." + texType.append(number);
            shader->SetInt(uniformName, i);
            glBindTexture(GL_TEXTURE_2D, m_textures[i].id);
        }

        glActiveTexture(GL_TEXTURE0);
    }
}

void Material::Bind(ShaderManager &shaderManager) const {
    shaderManager.Bind(m_shader);

    m_shader->SetBool("useColor", m_useColor);

    if (m_useColor) {
        m_shader->SetVec3("material.color", m_color);
    } else {
        unsigned int diffuseNr = 1;
        unsigned int specularNr = 1;
        unsigned int normalNr = 1;
        unsigned int heightNr = 1;

        for (int i = 0; i < m_textures.size(); i++) {
            glActiveTexture(GL_TEXTURE0 + i);

            std::string number;
            std::string texType = m_textures[i].type;

            if      (texType == "texture_diffuse")  number = std::to_string(diffuseNr++);
            else if (texType == "texture_specular") number = std::to_string(specularNr++);
            else if (texType == "texture_normal")   number = std::to_string(normalNr++);
            else if (texType == "texture_height")   number = std::to_string(heightNr++);

            std::string uniformName = "material." + texType.append(number);
            m_shader->SetInt(uniformName, i);
            glBindTexture(GL_TEXTURE_2D, m_textures[i].id);
        }

        glActiveTexture(GL_TEXTURE0);
    }
}

void Material::Unbind() const {
    if (!m_useColor) {
        for (unsigned int i = 0; i < m_textures.size(); i++) {
            glActiveTexture(GL_TEXTURE0 + i);
            glBindTexture(GL_TEXTURE_2D, 0);
        }
        glActiveTexture(GL_TEXTURE0);
    }
}