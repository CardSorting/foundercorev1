#include "core/App.hpp"
#include "raylib.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>

static AppConfig parseArgs(int argc, char* argv[]) {
    AppConfig config;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--export") == 0) config.exportMode = true;
        else if (std::strcmp(argv[i], "--export-dir") == 0 && i + 1 < argc) config.exportDir = argv[++i];
        else if (std::strcmp(argv[i], "--export-fps") == 0 && i + 1 < argc) config.exportFps = std::stof(argv[++i]);
        else if (std::strcmp(argv[i], "--tempo") == 0 && i + 1 < argc) config.tempoSpeed = std::stof(argv[++i]);
        else if (std::strcmp(argv[i], "--rapid") == 0) config.tempoSpeed = 2.0f;
        else if (std::strcmp(argv[i], "--no-loop") == 0) config.attractLoop = false;
        else if (std::strcmp(argv[i], "--help") == 0 || std::strcmp(argv[i], "-h") == 0) {
            TraceLog(LOG_INFO,
                "FOUNDERCORE OpenAI Pilot — 9:16 vertical (1080×1920)\n"
                "Virtual canvas 270×480, ~80s runtime at 1.0x tempo\n\n"
                "  --export           PNG sequence export\n"
                "  --export-dir DIR   Output folder\n"
                "  --export-fps N     Frame rate (default 30)\n"
                "  --tempo N          Speed multiplier (default 1.0)\n"
                "  --rapid            2.0x prototype tempo\n"
                "  --no-loop          Stop after finale\n");
            std::exit(0);
        }
    }
    return config;
}

int main(int argc, char* argv[]) {
    App app(parseArgs(argc, argv));
    app.run();
    return 0;
}
