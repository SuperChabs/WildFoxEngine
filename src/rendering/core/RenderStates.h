/**
 * @file RenderStates.h
 * @brief
 *
 * @author SuperChabs
 * @date 04.12.26
 */

#pragma once

#include <array>
#include <compare>

#include <glad/glad.h>

enum class DepthType {
    DEPTH_DEFAULT,   //
    DEPTH_SKYBOX,    //
    DEPTH_READ_ONLY, //
    DEPTH_NONE,      //
    /// @warning DO NOT USE IT
    DEPTH_COUNT
};

struct DepthState {
    bool testEnabled  = true;
    bool writeEnabled = true;
    GLenum func       = GL_LESS;
};

enum class RasterType {
    RASTER_DEFAULT,    // for default geometry, back faces would not be drawing
    RASTER_NO_CULL,    // for sky-boxes, post-processing and for some reason for front and back faces
    RASTER_CULL_FRONT, // for shadows
    RASTER_WIREFRAME,  // well, for wireframe
    /// @warning DO NOT USE IT
    RASTER_COUNT
};

struct RasterState {
    bool cullEnabled   = true;
    GLenum cullFace    = GL_BACK;
    GLenum polygonMode = GL_FILL;
};

enum class BlendType {
    BLEND_OPAQUE,   // for opaque surfaces
    BLEND_ALPHA,    // for transparent surfaces
    BLEND_ADDITIVE, // for glow, fire and particles
    /// @warning DO NOT USE IT
    BLEND_COUNT
};

struct BlendState {
    bool enabled    = false;
    GLenum src      = GL_ONE;
    GLenum dst      = GL_ZERO;
    GLenum equation = GL_FUNC_ADD;
};

struct RenderParams {
    DepthType depthType   = DepthType::DEPTH_DEFAULT;
    RasterType rasterType = RasterType::RASTER_DEFAULT;
    BlendType blendType   = BlendType::BLEND_OPAQUE;

    auto operator<=>(const RenderParams &) const = default;
};

class RenderStates {
    std::array<DepthState,  static_cast<int>(DepthType::DEPTH_COUNT)>   m_depthStates;
    std::array<RasterState, static_cast<int>(RasterType::RASTER_COUNT)> m_rasterStates;
    std::array<BlendState,  static_cast<int>(BlendType::BLEND_COUNT)>   m_blendStates;

    DepthState  m_currentDepth;
    RasterState m_currentRaster;
    BlendState  m_currentBlend;

public:
    /// Instance shit getter
    static RenderStates &Get() {
        static RenderStates instance;
        return instance;
    }

    /// Delete these c++ shit cuz its singleton class, u know
    RenderStates(const RenderStates &) = delete;
    RenderStates &operator=(const RenderStates &) = delete;
    RenderStates(RenderStates &&) = delete;
    RenderStates &operator=(RenderStates &&) = delete;

    /// @brief Resets all render states
    void ForceAll();

    /// @name Frame-start state sync
    /// @note Call that method at the very beginning of a frame.
    /// @{
    /// Resets depth state unconditionally
    void ForceDepthState(DepthType id);
    /// Resets rasterizer state unconditionally
    void ForceRasterState(RasterType id);
    /// Resets blend state unconditionally
    void ForceBlendState(BlendType id);
    /// @}

    /// @name Per-frame state changes
    /// @note Call that method at the execution of a frame.
    ///       Skips the GL call if the requested state is already active.
    /// @{
    void SetDepthState(DepthType id);
    void SetRasterState(RasterType id);
    void SetBlendState(BlendType id);
    /// @}

private:
    /// shit
    RenderStates();
};
