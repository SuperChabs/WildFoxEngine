/**
 * @file UniformBufferObject.cpp
 * @brief
 *
 * @author SuperChabs
 * @date 01.12.26
 */

#include "UniformBufferObject.h"

#include "core/logging/Logger.h"

UniformBufferObject::~UniformBufferObject() {
    DeleteUBO();
}

void UniformBufferObject::CreateUBO(const size_t byteSize, const GLenum usageHint) {
    if (m_isBufferCreated) {
        Logger::Log(LogLevel::ERROR, "This UBO is already created!. You need to delete it before re-creating it!");
        return;
    }

    // generate buffer ID, bind it immediately and reserve space for it
    glGenBuffers(1, &m_bufferID);
    glBindBuffer(GL_UNIFORM_BUFFER, m_bufferID);
    glBufferData(GL_UNIFORM_BUFFER, static_cast<GLsizeiptr>(byteSize), nullptr, usageHint);

    // mark that the buffer has been created and store its size
    m_isBufferCreated = true;
    m_byteSize        = byteSize;
}

void UniformBufferObject::DeleteUBO() {
    if (!m_isBufferCreated){
        Logger::Log(LogLevel::ERROR, "Cannot delete already deleted or not created UBO!");
        return;
    }

    Logger::Log(LogLevel::INFO, "Deleting UBO with ID:" + std::to_string(m_bufferID));
    glDeleteBuffers(1, &m_bufferID);
    m_isBufferCreated = false;
}

void UniformBufferObject::BindUBO() const {
    if (!m_isBufferCreated) {
        Logger::Log(LogLevel::ERROR, "UBO is not created yet! You cannot bind it before you create it!");
        return;
    }

    glBindBuffer(GL_UNIFORM_BUFFER, m_bufferID);
}

void UniformBufferObject::BindBufferBaseToBindingPoint(const GLuint bindingPoint) const {
    if (!m_isBufferCreated) {
        Logger::Log(LogLevel::ERROR, "Could not bind buffer base to binding point " + std::to_string(bindingPoint) +
            ", because uniform buffer object is not created yet!");
        return;
    }

    glBindBufferBase(GL_UNIFORM_BUFFER, bindingPoint, m_bufferID);
}
