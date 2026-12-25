/**
 * @file Builder.h
 * @brief
 *
 * @author SuperChabs
 * @date 22.12.26
 */

#pragma once

#include <filesystem>

namespace Builder {
    bool Build(const std::filesystem::path &outDir);

    bool CopyDir(const std::filesystem::path &projectRel, const std::filesystem::path &dstDir);
    bool CopyFile(const std::filesystem::path &src, const std::filesystem::path &dstDir);
}
