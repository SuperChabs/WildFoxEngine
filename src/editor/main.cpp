#include "EditorEngine.h"
#include "core/logging/Logger.h"
#include "core/FilePath.h"

#include <cstdio>

namespace fs = std::filesystem;

// PROJECT_ROOT is absolute in dev builds (the source tree) and relative in portable ones,
// where it is resolved against the executable's folder instead of the working directory
static fs::path ProjectRoot() {
    const fs::path root = PROJECT_ROOT;
    if (root.is_absolute()) return root;

    std::error_code ec;
    const fs::path exe = fs::canonical("/proc/self/exe", ec);
    if (ec) return root;

    return exe.parent_path() / root;
}

int main() {
    const auto title = "WildFox Engine";

    const fs::path root = ProjectRoot();
    FilePath::SetRoot(root);

    // without its assets the editor has no shaders and would crash later with a segfault
    if (!fs::exists(root / "assets/configs/shaders.json")) {
        std::fprintf(stderr,
            "WildFox Editor: engine files not found in\n  %s\n"
            "The 'assets' folder must stay next to WildFoxEditor. Re-extract the archive.\n",
            (root / "assets").lexically_normal().string().c_str());
        return 1;
    }

    EditorEngine e(1640, 800, title);

    if (!e.Initialize()) {
        Logger::Log(LogLevel::ERROR, "Failed to initialize game");
        return -1;
    }

    e.Run();
    e.Shutdown();

    return 0;
}
