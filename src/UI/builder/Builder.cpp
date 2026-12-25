/**
 * @file Builder.cpp
 * @brief
 *
 * @author SuperChabs
 * @date 22.12.26
 */

#include "Builder.h"

#include "core/FilePath.h"
#include "core/logging/Logger.h"

namespace fs = std::filesystem;

constexpr auto opts = fs::copy_options::recursive |
                      fs::copy_options::overwrite_existing;

bool Builder::Build(const std::filesystem::path &outDir) {
    const fs::path binPath  = outDir / "bin";
    const fs::path dataPath = outDir / "data";

    std::error_code ec;
    for (const auto &dir : {binPath, dataPath}) {
        fs::create_directories(dir, ec);
        if (ec) {
            Logger::Log(LogLevel::CRITICAL,"Build: cannot create " + dir.generic_string() + ": " + ec.message());
            return false;
        }
    }

    if (!CopyDir(GAME_RUNTIME_DIR, binPath))
        return false;

    const bool ret = CopyDir("levels",                    dataPath / "levels")
                  && CopyDir("assets",            dataPath / "assets");

    return ret;
}
bool Builder::CopyDir(const std::filesystem::path &projectRel, const std::filesystem::path &dstDir) {
    const fs::path &src = FilePath::RelativeToAbsolute(projectRel);
    if (src.empty())
        return false;

    std::error_code ec;

    if (!fs::is_directory(src, ec)) {
        Logger::Log(LogLevel::CRITICAL, "Build: source is not a directory: " + src.generic_string());
        return false;
    }

    fs::create_directories(dstDir, ec);
    if (ec) {
        Logger::Log(LogLevel::CRITICAL, "Build: cannot create " + dstDir.generic_string() + ": " + ec.message());
        return false;
    }

    fs::copy(src, dstDir, opts, ec);
    if (ec) {
        Logger::Log(LogLevel::CRITICAL, "Build: copy " + src.generic_string() + " -> " + dstDir.generic_string()
            + " failed: " + ec.message());
        return false;
    }

    return true;
}
bool Builder::CopyFile(const std::filesystem::path &src, const std::filesystem::path &dstDir) {
    std::error_code ec;

    if (!fs::is_regular_file(src, ec)) {
        Logger::Log(LogLevel::CRITICAL, "Build: file not found: " + src.generic_string());
        return false;
    }

    fs::create_directories(dstDir, ec);
    if (ec) {
        Logger::Log(LogLevel::CRITICAL, "Build: cannot create " + dstDir.generic_string() + ": " + ec.message());
        return false;
    }

    fs::copy_file(src, dstDir / src.filename(), fs::copy_options::overwrite_existing, ec);
    if (ec) {
        Logger::Log(LogLevel::CRITICAL, "Build: copy " + src.generic_string() + " -> " + dstDir.generic_string()
            + " failed: " + ec.message());
        return false;
    }

    return true;
}
