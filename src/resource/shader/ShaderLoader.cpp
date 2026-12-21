#include "ShaderLoader.h"

#include "core/FilePath.h"

ShaderSource ShaderLoader::LoadShader(const std::string &vs, const std::string &fs, const std::string &gs) {
    ShaderSource source;

    if (gs != "") {
        source =
        {
            .vertex   = FileToString(vs),
            .fragment = FileToString(fs),
            .geometry = FileToString(gs)
        };
    } else {
        source =
        {
            .vertex = FileToString(vs),
            .fragment = FileToString(fs)
        };
    }

    const std::string paths = vs + ", " + fs + (gs.empty() ? "" : ", " + gs);

    if (source.vertex.empty() || source.fragment.empty() || (!gs.empty() && source.geometry.empty()))
        Logger::Log(LogLevel::ERROR, "Failed to load shader from paths: " + paths);
    else
        Logger::Log(LogLevel::INFO, "Shader source loaded from paths: " + paths);

    return source;
}

std::string ShaderLoader::FileToString(const std::string &path) {
    namespace fs = std::filesystem;

    const auto &fullPath = FilePath::RelativeToAbsolute(path);
    if (fullPath.empty())
        return {};

    if (!fs::exists(fullPath)) {
        Logger::Log(LogLevel::ERROR, "Shader file not found: " + fullPath.string());
        return "";
    }

    std::ifstream file(fullPath);
    if (!file.is_open()) {
        Logger::Log(LogLevel::ERROR, "Failed to open shader file: " + fullPath.string());
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    std::string content = buffer.str();

    if (content.empty()) {
        Logger::Log(LogLevel::ERROR, "Shader file is empty: " + fullPath.string());
        return "";
    }

    return content;
}