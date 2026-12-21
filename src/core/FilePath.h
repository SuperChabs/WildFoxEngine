/**
 * @file FilePath.h
 * @brief
 *
 * @author SuperChabs
 * @date 20.12.26
 */

#pragma once

#include <filesystem>

class FilePath {
public:
    static void SetRoot(const std::filesystem::path &root);

    static bool IsPathRight(const std::filesystem::path &path);

    static bool IsPathRightStrict(const std::filesystem::path &path);

    static std::filesystem::path RelativeToAbsolute(const std::filesystem::path &path);
    static std::filesystem::path AbsoluteToRelative(const std::filesystem::path &path);

private:
    inline static std::filesystem::path m_rootPath;

    static bool HasRoot();
    static std::filesystem::path Resolve(const std::filesystem::path &path);
    static bool ToRelative(const std::filesystem::path &abs, std::filesystem::path &rel);
};


