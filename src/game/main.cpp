#include "engine/Engine.h"

#include "core/FilePath.h"
#include "core/logging/Logger.h"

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

    FilePath::SetRoot(root / "../../data");

    Engine e(1640, 800, title);

    if (!e.Initialize()) {
        Logger::Log(LogLevel::ERROR, "Failed to initialize game");
        return -1;
    }

    e.Run();
    e.Shutdown();

    return 0;
}
