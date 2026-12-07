/**
 * @file ShaderStorageBufferObject.h
 * @brief
 *
 * @author SuperChabs
 * @date 05.12.26
 */

#pragma once

#include <cstddef>
#include <cstdint>

#include <glad/glad.h>

/**
 * @class ShaderStorageBufferObject
 * @brief SSBO wrapper for OpenGL
 */
class ShaderStorageBufferObject {
    GLuint m_bufferID  = 0;
    GLuint m_slot      = 0;
    GLenum m_usageHint = 0;
    size_t m_capacity  = 0;

    bool m_isBufferCreated = false;

public:
    explicit ShaderStorageBufferObject(const uint8_t slot) : m_slot(slot) {}
    ~ShaderStorageBufferObject();

    ShaderStorageBufferObject(const ShaderStorageBufferObject &)            = delete;
    ShaderStorageBufferObject &operator=(const ShaderStorageBufferObject &) = delete;
    ShaderStorageBufferObject(ShaderStorageBufferObject &&)                 = delete;
    ShaderStorageBufferObject &operator=(ShaderStorageBufferObject &&)      = delete;

    void CreateSSBO(size_t byteSize, GLenum usageHint);
    void DeleteSSBO();

    void Reserve(size_t bytes);
    void SetData(const void *pData, size_t bytes);
    void SetSubData(const void* pData, size_t bytes, size_t offset) const;

    void Bind() const;

    GLuint GetID()       const { return m_bufferID; }
    size_t GetCapacity() const { return m_capacity; }
};
