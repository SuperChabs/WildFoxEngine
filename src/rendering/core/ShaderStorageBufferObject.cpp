/**
 * @file ShaderStorageBufferObject.cpp
 * @brief
 *
 * @author SuperChabs
 * @date 05.12.26
 */

#include "ShaderStorageBufferObject.h"

#include <algorithm>

#include "core/logging/Logger.h"

ShaderStorageBufferObject::~ShaderStorageBufferObject() {
    DeleteSSBO();
}

void ShaderStorageBufferObject::CreateSSBO(const size_t byteSize, const GLenum usageHint) {
    if (m_isBufferCreated) {
        Logger::Log(LogLevel::ERROR, "This SSBO is already created!. You need to delete it before re-creating it!");
        return;
    }

    // generate buffer ID, bind it immediately and reserve space for it
    glCreateBuffers(1, &m_bufferID);
    glNamedBufferData(m_bufferID, byteSize, nullptr, usageHint);

    // mark that the buffer has been created and store its size
    m_isBufferCreated = true;
    m_capacity        = byteSize;
    m_usageHint       = usageHint;

    // bind
    Bind();
}

void ShaderStorageBufferObject::DeleteSSBO() {
    if (!m_isBufferCreated) {
        Logger::Log(LogLevel::ERROR, "Cannot delete already deleted or not created SSBO!");
        return;
    }

    Logger::Log(LogLevel::INFO, "Deleting SSBO with ID:" + std::to_string(m_bufferID));
    glDeleteBuffers(1, &m_bufferID);
    m_isBufferCreated = false;
    m_capacity        = 0;
    m_bufferID        = 0;
}

void ShaderStorageBufferObject::Reserve(const size_t bytes) {
    if (!m_isBufferCreated) {
        Logger::Log(LogLevel::ERROR, "Cannot reallocate memory for not created SSBO");
        return;
    }

    if (bytes <= m_capacity)
        return;

    m_capacity = std::max(bytes, m_capacity * 2);

    glNamedBufferData(m_bufferID, m_capacity, nullptr, m_usageHint);
}

void ShaderStorageBufferObject::SetData(const void *pData, const size_t bytes) {
    Reserve(bytes);
    SetSubData(pData, bytes, 0);
}

void ShaderStorageBufferObject::SetSubData(const void *pData, const size_t bytes, const size_t offset) const {
    if (offset + bytes > m_capacity) {
        Logger::Log(LogLevel::ERROR, "SSBO overflow: " + std::to_string(offset + bytes) +
            ", " + std::to_string(m_capacity));
        return;
    }

    if (bytes == 0)
        return;

    glNamedBufferSubData(m_bufferID, offset, bytes, pData);
}

void ShaderStorageBufferObject::Bind() const {
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, m_slot, m_bufferID);
}
