#include "engine/Engine.h"

#include "core/FilePath.h"
#include "core/logging/Logger.h"

#include <cstdio>

namespace fs = std::filesystem;

int main() {
    const auto title = "WildFox Game";

    fs::path root{};

#ifdef __linux__
    std::error_code ec;

    root = fs::weakly_canonical("/proc/self/exe", ec);

    if (ec) {
        Logger::Log(LogLevel::CRITICAL, "PATH NOT FOUND: " + ec.message());
        return -1;
    }
#elifdef _WIN32
#error "FilePath root: not implemented for Okoshki"
#endif

    const fs::path dataRoot = (root / "../../data").lexically_normal();
    FilePath::SetRoot(dataRoot);

    // the most common mistake: running the runtime template (game_runtime/) instead of a built game
    if (!fs::exists(dataRoot / "assets")) {
        std::fprintf(stderr,
            "WildFox Game: game data not found in\n  %s\n"
            "This executable is meant to be run from a built game (MyGame/bin/WildFoxGame).\n"
            "Build one from the editor: File > Build Game (Ctrl+B).\n",
            dataRoot.string().c_str());
        return 1;
    }

    Engine e(1640, 800, title);

    if (!e.Initialize()) {
        Logger::Log(LogLevel::ERROR, "Failed to initialize game");
        return -1;
    }

    e.Run();
    e.Shutdown();

    return 0;
}
