/**
 * @file FilePath.cpp
 * @brief
 *
 * @author SuperChabs
 * @date 20.12.26
 */

#include "FilePath.h"

#include "logging/Logger.h"

namespace fs = std::filesystem;

bool FilePath::HasRoot() {
    if (m_rootPath.empty()) {
        Logger::Log(LogLevel::ERROR, "FilePath root is not set!");
        return false;
    }
    return true;
}

fs::path FilePath::Resolve(const fs::path &path) {
    return (path.is_absolute() ? path : m_rootPath / path).lexically_normal();
}

bool FilePath::ToRelative(const fs::path &abs, fs::path &rel) {
    rel = abs.lexically_relative(m_rootPath);

    if (rel.empty()) {
        Logger::Log(LogLevel::ERROR, "Path is unrelated to root (" + abs.generic_string() + ")");
        return false;
    }
    if (*rel.begin() == "..") {
        Logger::Log(LogLevel::ERROR, "Path escapes root (" + abs.generic_string() + ")");
        return false;
    }
    return true;
}

void FilePath::SetRoot(const fs::path &root) {
    if (root.empty()) {
        Logger::Log(LogLevel::ERROR, "SetRoot: root path is empty!");
        return;
    }

    std::error_code ec;
    fs::path canon = fs::weakly_canonical(root, ec);
    if (ec) {
        Logger::Log(LogLevel::ERROR,
            "SetRoot: cannot resolve root (" + root.generic_string() + "): " + ec.message());
        canon = root.lexically_normal();
    }

    m_rootPath = std::move(canon);
}

bool FilePath::IsPathRight(const fs::path &path) {
    if (path.empty()) {
        Logger::Log(LogLevel::ERROR, "Path is empty!");
        return false;
    }
    if (!HasRoot())
        return false;

    fs::path rel;
    return ToRelative(Resolve(path), rel);
}

bool FilePath::IsPathRightStrict(const fs::path &path) {
    if (!IsPathRight(path))
        return false;

    std::error_code ec;
    const fs::path abs = fs::weakly_canonical(Resolve(path), ec);
    if (ec) {
        Logger::Log(LogLevel::ERROR,
            "Cannot resolve path (" + path.generic_string() + "): " + ec.message());
        return false;
    }

    fs::path rel;
    return ToRelative(abs, rel);
}

fs::path FilePath::RelativeToAbsolute(const fs::path &path) {
    if (path.empty()) {
        Logger::Log(LogLevel::ERROR, "RelativeToAbsolute: path is empty!");
        return {};
    }
    if (!HasRoot())
        return {};

    const fs::path abs = Resolve(path);

    fs::path rel;
    if (!ToRelative(abs, rel))
        return {};

    return abs;
}

fs::path FilePath::AbsoluteToRelative(const fs::path &path) {
    if (path.empty()) {
        Logger::Log(LogLevel::ERROR, "AbsoluteToRelative: path is empty!");
        return {};
    }
    if (!HasRoot())
        return {};

    fs::path rel;
    if (!ToRelative(weakly_canonical(path), rel))
        return {};

    return rel;
}
