#pragma once

#include <glm/glm.hpp>

#include <string>
#include <memory>
#include <vector>

#include "resource/shader/ShaderManager.h"
#include "resource/material/Material.h"
#include "rendering/MeshRenderer.h"
#include "rendering/MeshData.h"

class Mesh {
    std::unique_ptr<MeshRenderer> meshRenderer;
    std::shared_ptr<Material> material;
    std::vector<Vertex> vertices;

public:
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures);

    Mesh(MeshRenderer *rendererPtr, Material *materialPtr);

    void Draw(ShaderManager &shaderManager, const std::string &name, GLuint baseInstance = 0,
        GLuint instanceCount = 1) const;

    void Draw(ShaderManager &shaderManager, const std::string &name, const std::shared_ptr<Material> &externalMaterial,
        GLuint baseInstance = 0, GLuint instanceCount = 1) const;

    void DrawDepthOnly(GLuint baseInstance = 0, GLuint instanceCount = 1) const;

    void SetColor(const glm::vec3 &color);

    void SetTextures(const std::vector<Texture> &textures);

    void SetMaterial(std::shared_ptr<Material> newMaterial);

    [[nodiscard]] glm::vec3 GetColor() const;

    [[nodiscard]] const std::vector<Vertex> &GetVertices() const;

    MeshRenderer *GetMeshRenderer();

    std::shared_ptr<Material> GetMaterial();
};