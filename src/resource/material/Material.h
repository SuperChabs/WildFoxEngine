#pragma once

#include <string>
#include <vector>
#include <glm/glm.hpp>

#include "rendering/MeshData.h"
#include "rendering/core/RenderStates.h"
#include "resource/shader/ShaderManager.h"

class Material {
    ShaderObj *m_shader = nullptr;

    RenderParams m_params{};

    std::vector<Texture> m_textures;

    std::string m_name;
    std::string m_type;

    glm::vec3 m_color;

    bool m_useColor = false;

public:
    explicit Material(const std::vector<Texture> &textures, const std::string &materialName = "unnamed");
    explicit Material(const glm::vec3 &solidColor, const std::string &materialName = "unnamed");

    Material &operator=(const Material &rhs);

    void Bind(ShaderManager &shaderManager, ShaderObj *shader) const;
    void Bind(ShaderManager &shaderManager) const;

    void Unbind() const;

    void SetColor(const glm::vec3 &newColor) {
        m_color = newColor;
        m_useColor = true;
        m_textures.clear();
    }

    void SetTextures(const std::vector<Texture> &newTextures) {
        m_textures = newTextures;
        m_useColor = false;
    }

    void SetColorUsing(const bool newUsing)          { m_useColor = newUsing; }
    void SetName(const std::string &newName)         { m_name     = newName;  }
    void SetType(const std::string &newType)         { m_type     = newType;  }
    void SetRenderParams(const RenderParams &params) { m_params   = params;   }
    void SetShaderObj(ShaderObj &shader)             { m_shader   = &shader;  }

    const std::vector<Texture> &GetTextures() const { return m_textures;        }
    size_t GetTextureCount()                  const { return m_textures.size(); }
    glm::vec3 GetColor()                      const { return m_color;           }
    const std::string &GetName()              const { return m_name;            }
    const std::string &GetType()              const { return m_type;            }
    const RenderParams &GetParams()           const { return m_params;          }
    ShaderObj *GetShaderObj()                 const { return m_shader;          }

    bool IsUsingColor() const { return m_useColor; }
};