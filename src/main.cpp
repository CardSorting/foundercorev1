#include "core/App.hpp"
#include "raylib.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

static AppConfig parseArgs(int argc, char* argv[]) {
    AppConfig config;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--export") == 0) config.exportMode = true;
        else if (std::strcmp(argv[i], "--tiktok") == 0) {
            config.exportMode = true;
            config.exportDir = "export/tiktok_frames";
            config.initialExportLayout = ExportLayout::Vertical;
        }
        else if (std::strcmp(argv[i], "--youtube-shorts") == 0 || std::strcmp(argv[i], "--shorts") == 0) {
            config.exportMode = true;
            config.exportDir = "export/shorts_frames";
            config.initialExportLayout = ExportLayout::Vertical;
        }
        else if (std::strcmp(argv[i], "--instagram-reels") == 0 || std::strcmp(argv[i], "--reels") == 0) {
            config.exportMode = true;
            config.exportDir = "export/reels_frames";
            config.initialExportLayout = ExportLayout::Vertical;
        }
        else if (std::strcmp(argv[i], "--export-dir") == 0 && i + 1 < argc) config.exportDir = argv[++i];
        else if (std::strcmp(argv[i], "--export-fps") == 0 && i + 1 < argc) config.exportFps = std::stof(argv[++i]);
        else if (std::strcmp(argv[i], "--tempo") == 0 && i + 1 < argc) config.tempoSpeed = std::stof(argv[++i]);
        else if (std::strcmp(argv[i], "--subtitles") == 0) config.subtitles = true;
        else if (std::strcmp(argv[i], "--rapid") == 0) config.tempoSpeed = 2.0f;
        else if (std::strcmp(argv[i], "--no-loop") == 0) config.attractLoop = false;
        else if (std::strcmp(argv[i], "--help") == 0 || std::strcmp(argv[i], "-h") == 0) {
            std::printf(
                "FOUNDERCORE OpenAI Pilot — 16:9 Horizontal (1920×1080)\n"
                "Desktop-Safe Preview: F1 (480p) / F2 (720p) / F3 (1080p)\n"
                "Also supports 1:1 Square and 9:16 Vertical exports.\n\n"
                "  --export           PNG sequence export\n"
                "  --tiktok           Export profile: TikTok 1080×1920\n"
                "  --shorts           Export profile: YouTube Shorts 1080×1920\n"
                "  --reels            Export profile: Instagram Reels 1080×1920\n"
                "  --export-dir DIR   Output folder\n"
                "  --export-fps N     Frame rate (default 30)\n"
                "  --tempo N          Speed multiplier (default 1.0)\n"
                "  --subtitles        Render caption-safe narration subtitles\n"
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
