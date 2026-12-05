/**
 * @file RenderStates.cpp
 * @brief
 *
 * @author SuperChabs
 * @date 04.12.26
 */

#include "RenderStates.h"

RenderStates::RenderStates() {
    m_depthStates[(int) DepthType::DEPTH_DEFAULT]       = {true,  true,         GL_LESS};
    m_depthStates[(int) DepthType::DEPTH_SKYBOX]        = {true,  false,        GL_LEQUAL};
    m_depthStates[(int) DepthType::DEPTH_READ_ONLY]     = {true,  false,        GL_LESS};
    m_depthStates[(int) DepthType::DEPTH_NONE]          = {false, false,        GL_NEVER};

    m_rasterStates[(int) RasterType::RASTER_DEFAULT]    = {true,  GL_BACK,      GL_FILL};
    m_rasterStates[(int) RasterType::RASTER_NO_CULL]    = {false, GL_BACK,      GL_FILL};
    m_rasterStates[(int) RasterType::RASTER_CULL_FRONT] = {true,  GL_FRONT,     GL_FILL};
    m_rasterStates[(int) RasterType::RASTER_WIREFRAME]  = {false, GL_BACK,      GL_LINE};

    m_blendStates[(int) BlendType::BLEND_OPAQUE]        = {false, GL_ONE,       GL_ZERO,                GL_FUNC_ADD};
    m_blendStates[(int) BlendType::BLEND_ALPHA]         = {true,  GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_FUNC_ADD};
    m_blendStates[(int) BlendType::BLEND_ADDITIVE]      = {true,  GL_ONE,       GL_ONE,                 GL_FUNC_ADD};

    m_currentDepth  = m_depthStates[0];  // DEPTH_DEFAULT
    m_currentRaster = m_rasterStates[0]; // RASTER_DEFAULT
    m_currentBlend  = m_blendStates[0];  // BLEND_OPAQUE
}

void RenderStates::ForceAll() {
    ForceBlendState(BlendType::BLEND_OPAQUE);
    ForceDepthState(DepthType::DEPTH_DEFAULT);
    ForceRasterState(RasterType::RASTER_DEFAULT);
}

void RenderStates::ForceDepthState(DepthType id) {
    const auto &newState = m_depthStates[static_cast<int>(id)];

    if (newState.testEnabled)
        glEnable(GL_DEPTH_TEST);
    else
        glDisable(GL_DEPTH_TEST);

    if (newState.writeEnabled)
        glDepthMask(GL_TRUE);
    else
        glDepthMask(GL_FALSE);

    glDepthFunc(newState.func);

    m_currentDepth = newState;
}

void RenderStates::ForceRasterState(RasterType id) {
    const auto &newState = m_rasterStates[static_cast<int>(id)];

    if (newState.cullEnabled)
        glEnable(GL_CULL_FACE);
    else
        glDisable(GL_CULL_FACE);

    glCullFace(newState.cullFace);

    glPolygonMode(GL_FRONT_AND_BACK, newState.polygonMode);

    m_currentRaster = newState;
}

void RenderStates::ForceBlendState(BlendType id) {
    const auto &newState = m_blendStates[static_cast<int>(id)];

    if (!newState.enabled)
        glDisable(GL_BLEND);
    else
        glEnable(GL_BLEND);

    glBlendEquation(newState.equation);

    glBlendFunc(newState.src, newState.dst);

    m_currentBlend = newState;
}

void RenderStates::SetDepthState(DepthType id) {
    const auto &newState = m_depthStates[static_cast<int>(id)];

    if (newState.testEnabled != m_currentDepth.testEnabled) {
        if (newState.testEnabled)
            glEnable(GL_DEPTH_TEST);
        else
            glDisable(GL_DEPTH_TEST);
    }

    if (newState.writeEnabled != m_currentDepth.writeEnabled) {
        if (newState.writeEnabled)
            glDepthMask(GL_TRUE);
        else
            glDepthMask(GL_FALSE);
    }

    if (newState.func != m_currentDepth.func)
        glDepthFunc(newState.func);

    m_currentDepth = newState;
}

void RenderStates::SetRasterState(RasterType id) {
    const auto &newState = m_rasterStates[static_cast<int>(id)];

    if (newState.cullEnabled != m_currentRaster.cullEnabled) {
        if (newState.cullEnabled)
            glEnable(GL_CULL_FACE);
        else
            glDisable(GL_CULL_FACE);
    }

    if (newState.cullFace != m_currentRaster.cullFace)
        glCullFace(newState.cullFace);

    if (newState.polygonMode != m_currentRaster.polygonMode)
        glPolygonMode(GL_FRONT_AND_BACK, newState.polygonMode);

    m_currentRaster = newState;
}

void RenderStates::SetBlendState(BlendType id) {
    const auto &newState = m_blendStates[static_cast<int>(id)];

    if (newState.enabled != m_currentBlend.enabled) {
        if (!newState.enabled)
            glDisable(GL_BLEND);
        else
            glEnable(GL_BLEND);
    }

    if (newState.equation != m_currentBlend.equation)
        glBlendEquation(newState.equation);

    if (newState.src != m_currentBlend.src || newState.dst != m_currentBlend.dst)
        glBlendFunc(newState.src, newState.dst);

    m_currentBlend = newState;
}