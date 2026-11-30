#pragma once

#include <string>
#include <memory>
#include <vector>

#include "ECS/components/Camera.h"
#include "ECS/components/Transform.h"
#include "rendering/passes/RenderPass.h"
#include "rendering/core/GLContext.h"
#include "resource/shader/ShaderManager.h"
#include "rendering/core/Framebuffer.h"

class RenderPipeline {
protected:
    std::string name;
    std::vector<std::unique_ptr<RenderPass>> passes;
    GLContext *context;
    ShaderManager *shaderManager;

    std::unique_ptr<Framebuffer> m_sceneFBO;

public:
    RenderPipeline(const std::string &n, GLContext *ctx, ShaderManager *sm);

    virtual ~RenderPipeline() = default;

    virtual void Initialize() = 0;

    void Execute(c_Camera &camera, c_Transform &transform, c_CameraOrientation &orientation, int width, int height);
    void AddPass(std::unique_ptr<RenderPass> pass);

    RenderPass *GetPass(const std::string &passName);
    [[nodiscard]] const std::string &GetName() const;
    [[nodiscard]] size_t GetPassCount() const;
};
