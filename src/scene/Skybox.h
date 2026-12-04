#pragma once

#include <string>
#include <memory>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "rendering/core/VertexBuffer.h"
#include "rendering/core/VertexArray.h"
#include "resource/shader/ShaderManager.h"

class Skybox {
    std::unique_ptr<VertexArray> skyboxVAO;
    std::unique_ptr<VertexBuffer> skyboxVBO;

    GLuint cubeMapTexture;

    std::string shaderName;

    void SetupSkybox();

public:
    Skybox(GLuint cubeMapTex, std::string shaderName);

    void Render(ShaderManager &shaderManager) const;

    void SetShader(const std::string &newShaderName) { shaderName = newShaderName; }
    void SetCubeMapTexture(const GLuint newCubeMap)  { cubeMapTexture = newCubeMap; }

    [[nodiscard]] std::string GetShader()  const { return shaderName; }
    [[nodiscard]] GLuint      GetTexture() const { return cubeMapTexture; }
    [[nodiscard]] GLint       GetVAO()     const { return skyboxVAO->GetID(); }
};