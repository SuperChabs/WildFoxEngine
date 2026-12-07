
/**
 * @file UniformBufferObject.h
 * @brief
 *
 * @author SuperChabs
 * @date 01.12.26
 */

#pragma once

#include <glad/glad.h>

#include "core/logging/Logger.h"

/**
 * @class UniformBufferObject
 * @brief Abstraction on OpenGL UBO
 */
class UniformBufferObject {
    GLuint m_bufferID{0};
    size_t m_byteSize{};

    bool m_isBufferCreated = false;

public:
    UniformBufferObject() = default;
    ~UniformBufferObject();

    UniformBufferObject(const UniformBufferObject &)            = delete;
    UniformBufferObject &operator=(const UniformBufferObject &) = delete;
    UniformBufferObject &operator=(UniformBufferObject &&)      = delete;

    void CreateUBO(size_t byteSize, GLenum usageHint = GL_STREAM_DRAW);
    void DeleteUBO();

    void BindUBO() const;
    void BindBufferBaseToBindingPoint(GLuint bindingPoint) const;

    template <typename T>
    void SetBufferData(const size_t offset, const T *pData) const {
        if (!m_isBufferCreated) {
            Logger::Log(LogLevel::ERROR, "Could not set data because UBO is not created yet!");
            return;
        }

        if (offset >= m_byteSize) {
            Logger::Log(LogLevel::ERROR, "Tried to set data of uniform buffer object at offset " +
                std::to_string(offset) + ", but it's beyond buffer size " + std::to_string(m_byteSize)
                + ", will be ignored...");
            return;
        }

        const size_t dataSize = sizeof(T);
        if (offset + dataSize > m_byteSize) {
            Logger::Log(LogLevel::ERROR, "Could not set data because it would overflow the buffer! Offset: "
                + std::to_string(offset) + ", data size: " + std::to_string(dataSize));
            return;
        }

        glNamedBufferSubData(m_bufferID, offset, dataSize, pData);
    }

    [[nodiscard]] GLuint GetBufferID() const { return m_bufferID; }
};
