/**
 * @file ShaderObject.h
 * @brief
 *
 * @author SuperChabs
 * @date 13.12.26
 */

#pragma once

#include <unordered_map>
#include <string>
#include <span>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <core/logging/Logger.h>
#include <glm/gtc/type_ptr.hpp>

struct ShaderObj {
    std::unordered_map<std::string, GLint> cache;
    std::string name;
    GLuint ID;

    void BindUniformBlockToBindingPoint(const std::string &uniformBlockName, const GLuint bindingPoint) const {
        const auto blockIndex = GetUniformBlockIndex(uniformBlockName);
        if (blockIndex != GL_INVALID_INDEX)
            glUniformBlockBinding(ID, blockIndex, bindingPoint);
    }

    GLint GetUniformLocation(const std::string &uniformName) {
        GLint location = 0;

        const auto it = cache.find(uniformName);

        if (it == cache.end()) {
            location = glGetUniformLocation(ID, uniformName.c_str());
            cache.insert({uniformName, location});
        }
        else {
            location = it->second;
        }

        return location;
    }

    GLuint GetUniformBlockIndex(const std::string &uniformBlockName) const {
        if (!IsValid()) {
            Logger::Log(LogLevel::ERROR, "Cannot get index of uniform block " + uniformBlockName +
                ", when shader program is not valid!");
            return GL_INVALID_INDEX;
        }

        const GLuint result = glGetUniformBlockIndex(ID, uniformBlockName.c_str());
        if (result == GL_INVALID_INDEX) {
            Logger::Log(LogLevel::ERROR, "Cannot get index of uniform block " + uniformBlockName +
                ", check if such uniform block really exists!");
        }
        return result;
    }

    size_t GetUniformBLockSize(const std::string &uniformBlockName) const {
        if (!IsValid()) {
            Logger::Log(LogLevel::ERROR, "Cannot get size of uniform block " + uniformBlockName +
                ", when shader program is not valid!");
            return GL_INVALID_INDEX;
        }

        GLint size = 0;
        const GLuint uniformBlockIndex = GetUniformBlockIndex(uniformBlockName);
        glGetActiveUniformBlockiv(ID, uniformBlockIndex, GL_UNIFORM_BLOCK_DATA_SIZE, &size);
        if (size == GL_INVALID_INDEX) {
            Logger::Log(LogLevel::ERROR, "Cannot get size of uniform block " + uniformBlockName +
                ", check if such uniform block really exists!");
        }
        return size;
    }

    [[nodiscard]] bool IsValid() const { return ID != 0; }

    bool operator ==(const ShaderObj &other) const {
        return this->name == other.name && this->ID == other.ID;
    }

    void SetInt(const std::string &variableName, const int v) {
        glProgramUniform1i(ID, GetUniformLocation(variableName), v);
    }

    void SetBool(const std::string &variableName, const bool v) {
        glProgramUniform1i(ID, GetUniformLocation(variableName), (int) v);
    }

    void SetFloat(const std::string &variableName, const float v) {
        glProgramUniform1f(ID, GetUniformLocation(variableName), v);
    }

    void SetVec2(const std::string &variableName, const glm::vec2 &v) {
        glProgramUniform2fv(ID, GetUniformLocation(variableName), 1, &v[0]);
    }

    void SetVec3(const std::string &variableName, const glm::vec3 &v) {
        glProgramUniform3fv(ID, GetUniformLocation(variableName), 1, &v[0]);
    }

    void SetVec4(const std::string &variableName, const glm::vec4 &v) {
        glProgramUniform4fv(ID, GetUniformLocation(variableName), 1, &v[0]);
    }

    void SetMat4(const std::string &variableName, const glm::mat4 &m) {
        glProgramUniformMatrix4fv(ID, GetUniformLocation(variableName), 1, GL_FALSE, &m[0][0]);
    }

    void SetMat4(const std::string &variableName, const std::span<glm::mat4> m) {
        glProgramUniformMatrix4fv(ID, GetUniformLocation(variableName), static_cast<GLsizei>(m.size()), GL_FALSE,
            glm::value_ptr(m.data()[0]));
    }
};
