#include "ShaderManager.h"

#include <vector>

#include "core/logging/Logger.h"
#include "ShaderCompiler.h"

ShaderManager::~ShaderManager() { ClearAll(); }

void ShaderManager::Load() {
    const auto &shaderConfigs = m_scl.LoadShaderConfigs(SHADER_CONFIGS_FILE_PATH);

    for (auto &config: shaderConfigs) {
        if (m_shaders.contains(config.name)) {
            Logger::Log(LogLevel::WARNING, "Shader already loaded, skipping: " + config.name);
            continue;
        }

        ShaderSource source = ShaderLoader::LoadShader(RUNTIME_PATH + config.vertexPath,
                                                       RUNTIME_PATH + config.fragmentPath,
                                                       RUNTIME_PATH + config.geometryPath);
        if (source.vertex.empty() || source.fragment.empty()) {
            Logger::Log(LogLevel::ERROR,
                        "Failed to load shader source: " + config.name + " ( " + config.vertexPath + ", " + config.
                        fragmentPath + " )");
            continue;
        }

        GLuint glID = ShaderCompiler::CompileShader(source.vertex, source.fragment, source.geometry);
        if (glID == 0) {
            Logger::Log(LogLevel::ERROR, "Failed to compile shader: " + config.name);
            continue;
        }

        auto shader = std::make_unique<ShaderObj>();
        shader->ID = glID;
        shader->name = config.name;

        m_shaders[config.name] = std::move(shader);

        Logger::Log(LogLevel::INFO, "Shader loaded: " + config.name + " (GL ID: " + std::to_string(glID) + ")");
    }
}

bool ShaderManager::Reload(const std::string &name) {
    const std::vector<ShaderConfig> configs = m_scl.LoadShaderConfigs(SHADER_CONFIGS_FILE_PATH);

    const auto it = m_shaders.find(name);
    if (it == m_shaders.end()) {
        Logger::Log(LogLevel::WARNING, "Cannot reload - not loaded: " + name);
        return false;
    }

    ShaderObj *oldShader = it->second.get();
    const GLuint oldID = oldShader->ID;

    const ShaderConfig *config = nullptr;
    for (auto &c: configs)
        if (c.name == name) {
            config = &c;
            break;
        }

    if (!config) {
        Logger::Log(LogLevel::ERROR, "Config not found for shader: " + name);
        return false;
    }

    const ShaderSource newSource = ShaderLoader::LoadShader(SOURCE_PATH + config->vertexPath,
                                                            SOURCE_PATH + config->fragmentPath,
                                                            SOURCE_PATH + config->geometryPath);

    if (newSource.vertex.empty() || newSource.fragment.empty()) {
        Logger::Log(LogLevel::ERROR, "Failed to reload source: " + name);
        return false;
    }

    const GLuint newID = ShaderCompiler::CompileShader(newSource.vertex, newSource.fragment, newSource.geometry);
    if (newID == 0) {
        Logger::Log(LogLevel::ERROR, "Failed to recompile: " + name);
        return false;
    }

    glDeleteProgram(oldID);

    oldShader->ID = newID;
    oldShader->cache.clear();

    if (m_currentShader == oldID) {
        glUseProgram(newID);
        m_currentShader = newID;
    }

    Logger::Log(LogLevel::INFO, "Shader reloaded: " + name);
    return true;
}

void ShaderManager::ReloadAll() {
    const std::vector<ShaderConfig> configs = m_scl.LoadShaderConfigs(SHADER_CONFIGS_FILE_PATH);

    for (auto &s: m_shaders) {
        ShaderObj *oldShader = s.second.get();
        const GLuint oldID = oldShader->ID;

        const ShaderConfig *config = nullptr;
        for (auto &c: configs)
            if (c.name == s.second->name) {
                config = &c;
                break;
            }

        if (!config) {
            Logger::Log(LogLevel::ERROR, "Config not found for shader: " + s.second->name);
            continue;
        }

        ShaderSource newSource = ShaderLoader::LoadShader(SOURCE_PATH + config->vertexPath,
                                                          SOURCE_PATH + config->fragmentPath,
                                                          SOURCE_PATH + config->geometryPath);

        if (newSource.vertex.empty() || newSource.fragment.empty()) {
            Logger::Log(LogLevel::ERROR, "Failed to reload source: " + s.second->name);
            continue;
        }

        const GLuint newID = ShaderCompiler::CompileShader(newSource.vertex, newSource.fragment, newSource.geometry);
        if (newID == 0) {
            Logger::Log(LogLevel::ERROR, "Failed to recompile: " + s.second->name);
            continue;
        }

        glDeleteProgram(oldID);

        oldShader->ID = newID;
        oldShader->cache.clear();

        if (m_currentShader == oldID) {
            glUseProgram(newID);
            m_currentShader = newID;
        }

        Logger::Log(LogLevel::INFO, "Shader reloaded: " + s.second->name);
    }
}

void ShaderManager::UnLoad(const std::string &name) {
    auto it = m_shaders.find(name);
    if (it != m_shaders.end()) {
        GLuint id = it->second->ID;

        if (m_currentShader == id)
            Unbind();

        if (id != 0)
            glDeleteProgram(id);

        m_shaders.erase(it);
        Logger::Log(LogLevel::INFO, "Shader unloaded: " + name);
    }
}

void ShaderManager::Bind(const std::string &name) {
    Bind(GetShader(name));
}

void ShaderManager::Bind(const ShaderObj *shader) {
    if (shader && shader->IsValid() && m_currentShader != shader->ID) {
        glUseProgram(shader->ID);
        m_currentShader = shader->ID;
    }
}

void ShaderManager::BindUniformBlockToBindingPoint(const std::string &name, const std::string &uniformBlockName,
                                                   const GLuint bindingPoint) const {
    const auto blockIndex = GetUniformBlockIndex(name, uniformBlockName);
    if (blockIndex != GL_INVALID_INDEX) {
        const ShaderObj *shader = GetShader(name);
        glUniformBlockBinding(shader->ID, blockIndex, bindingPoint);
    }
}

void ShaderManager::Unbind() {
    glUseProgram(0);
    m_currentShader = 0;
}

void ShaderManager::ClearAll() {
    for (const auto &shader : m_shaders | std::views::values)
        if (shader->IsValid())
            glDeleteProgram(shader->ID);

    m_shaders.clear();
    m_currentShader = 0;
}

void ShaderManager::SetBool(const std::string &shaderName, const std::string &variableName, bool v) const {
    ShaderObj *shader = GetShader(shaderName);
    if (shader && shader->IsValid())
        shader->SetBool(variableName, v);
}

void ShaderManager::SetInt(const std::string &shaderName, const std::string &variableName, int v) const {
    ShaderObj *shader = GetShader(shaderName);
    if (shader && shader->IsValid())
        shader->SetInt(variableName, v);
}

void ShaderManager::SetFloat(const std::string &shaderName, const std::string &variableName, float v) const {
    ShaderObj *shader = GetShader(shaderName);
    if (shader && shader->IsValid())
        shader->SetFloat(variableName, v);
}

void ShaderManager::SetVec2(const std::string &shaderName, const std::string &variableName, const glm::vec2 &v) const {
    ShaderObj *shader = GetShader(shaderName);
    if (shader && shader->IsValid())
        shader->SetVec2(variableName, v);
}

void ShaderManager::SetVec3(const std::string &shaderName, const std::string &variableName, const glm::vec3 &v) const {
    ShaderObj *shader = GetShader(shaderName);
    if (shader && shader->IsValid())
        shader->SetVec3(variableName, v);
}

void ShaderManager::SetVec4(const std::string &shaderName, const std::string &variableName, const glm::vec4 &v) const {
    ShaderObj *shader = GetShader(shaderName);
    if (shader && shader->IsValid())
        shader->SetVec4(variableName, v);
}

void ShaderManager::SetMat4(const std::string &shaderName, const std::string &variableName, const glm::mat4 &m) const {
    ShaderObj *shader = GetShader(shaderName);
    if (shader && shader->IsValid())
        shader->SetMat4(variableName, m);
}

GLuint ShaderManager::GetUniformBlockIndex(const std::string &name, const std::string &uniformBlockName) const {
    const ShaderObj *shader = GetShader(name);

    return shader->GetUniformBlockIndex(uniformBlockName);
}

size_t ShaderManager::GetUniformBLockSize(const std::string &name, const std::string &uniformBlockName) const {
    const ShaderObj *shader = GetShader(name);

    return shader->GetUniformBLockSize(uniformBlockName);
}

ShaderObj *ShaderManager::GetShader(const std::string &name) const {
    auto it = m_shaders.find(name);
    if (it != m_shaders.end())
        return it->second.get();

    return nullptr;
}