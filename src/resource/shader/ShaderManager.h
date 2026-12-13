#pragma once

#include <string>
#include <memory>
#include <unordered_map>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "ShaderConfigLoader.h"
#include "ShaderLoader.h"
#include "ShaderObject.h"

class ShaderManager {
    using SHADER_MAP = std::unordered_map<std::string, std::unique_ptr<ShaderObj>>;

    ShaderConfigLoader m_scl;
    ShaderSource       m_source;
    SHADER_MAP         m_shaders;

    GLuint             m_currentShader = 0;

    constexpr static auto RUNTIME_PATH             = "../assets/shaders/";
    constexpr static auto SOURCE_PATH              = "../assets/shaders/";
    constexpr static auto SHADER_CONFIGS_FILE_PATH = "../assets/configs/shaders.json";

public:
    ~ShaderManager();

    void Load();
    bool Reload(const std::string &name);
    void ReloadAll();
    void UnLoad(const std::string &name);

    void Bind(const ShaderObj *shader);

    void Bind(const std::string &name);
    void BindUniformBlockToBindingPoint(const std::string &name, const std::string &uniformBlockName,
        GLuint bindingPoint) const;

    void Unbind();

    void ClearAll();

    void SetBool(const std::string &shaderName,  const std::string &variableName, bool  v) const;
    void SetInt(const std::string &shaderName,   const std::string &variableName, int   v) const;
    void SetFloat(const std::string &shaderName, const std::string &variableName, float v) const;
    void SetVec2(const std::string &shaderName,  const std::string &variableName, const glm::vec2 &v) const;
    void SetVec3(const std::string &shaderName,  const std::string &variableName, const glm::vec3 &v) const;
    void SetVec4(const std::string &shaderName,  const std::string &variableName, const glm::vec4 &v) const;
    void SetMat4(const std::string &shaderName,  const std::string &variableName, const glm::mat4 &m) const;

    GLuint GetUniformBlockIndex(const std::string &name, const std::string &uniformBlockName) const;
    size_t GetUniformBLockSize(const std::string &name,  const std::string &uniformBlockName) const;

    ShaderObj *GetShader(const std::string &name) const;
    const SHADER_MAP &GetShaderMap() /*--------*/ const { return m_shaders;        }
    GLuint GetCurrentShader() /*---------------*/ const { return m_currentShader;  }
    size_t GetCount() /*-----------------------*/ const { return m_shaders.size(); }

    bool IsShaderValid(const std::string &name)   const { return GetShader(name)->IsValid(); }
};