/**
 * @file TransparentPass.h
 * @brief
 *
 * @author SuperChabs
 * @date 15.12.26
 */

#pragma once

#include "GeometryPass.h"

class TransparentPass : public GeometryPass {
public:
    explicit TransparentPass(ShaderManager *sm);
};
