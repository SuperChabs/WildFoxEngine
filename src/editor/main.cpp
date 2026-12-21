#include "EditorEngine.h"
#include "core/logging/Logger.h"
#include "core/FilePath.h"

int main() {
    const auto title = "WildFox Engine";

    FilePath::SetRoot(PROJECT_ROOT);

    EditorEngine e(1640, 800, title);

    if (!e.Initialize()) {
        Logger::Log(LogLevel::ERROR, "Failed to initialize game");
        return -1;
    }

    e.Run();
    e.Shutdown();

    return 0;
}
