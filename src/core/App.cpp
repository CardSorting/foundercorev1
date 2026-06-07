#include "core/App.hpp"
#include "render/Palette.hpp"
#include "core/NarrationBeats.hpp"
#include "systems/MachineLife.hpp"

#include "scenes/SceneColdOpen.hpp"
#include "scenes/SceneRewind.hpp"
#include "scenes/SceneBeforeAIRace.hpp"
#include "scenes/SceneOpenAIAppears.hpp"
#include "scenes/SceneTheMission.hpp"
#include "scenes/SceneComputeChanges.hpp"
#include "scenes/SceneMicrosoftPartnership.hpp"
#include "scenes/SceneChatGPTLaunch.hpp"
#include "scenes/SceneIndustryReacts.hpp"
#include "scenes/SceneAIRaceBegins.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>

App::App(const AppConfig& config) : config_(config) {
    director_.addScene(std::make_unique<SceneColdOpen>());
    director_.addScene(std::make_unique<SceneRewind>());
    director_.addScene(std::make_unique<SceneBeforeAIRace>());
    director_.addScene(std::make_unique<SceneOpenAIAppears>());
    director_.addScene(std::make_unique<SceneTheMission>());
    director_.addScene(std::make_unique<SceneComputeChanges>());
    director_.addScene(std::make_unique<SceneMicrosoftPartnership>());
    director_.addScene(std::make_unique<SceneChatGPTLaunch>());
    director_.addScene(std::make_unique<SceneIndustryReacts>());
    director_.addScene(std::make_unique<SceneAIRaceBegins>());

    director_.setAttractLoop(config_.attractLoop);
    director_.tempo().setSpeed(config_.tempoSpeed);
    exporter_.setOutputDir(config_.exportDir);
    exporter_.setFps(config_.exportFps);
}

App::~App() {
    canvas_.shutdown();
    CloseWindow();
}

void App::handleInput() {
    if (IsKeyPressed(KEY_SPACE)) exporter_.setEnabled(!exporter_.enabled());
    if (IsKeyPressed(KEY_S)) {
        exporter_.ensureDir();
        char path[512];
        std::snprintf(path, sizeof(path), "%s/screenshot_%lld.png",
                      config_.exportDir.c_str(), static_cast<long long>(GetTime() * 1000.0));
        TakeScreenshot(path);
    }
    if (IsKeyPressed(KEY_R)) director_.restart();
    if (IsKeyPressed(KEY_P)) director_.togglePaused();
    if (IsKeyPressed(KEY_RIGHT)) director_.goToScene(director_.currentIndex() + 1);
    if (IsKeyPressed(KEY_LEFT)) director_.goToScene(director_.currentIndex() - 1);
    if (IsKeyPressed(KEY_ZERO)) director_.goToScene(0);
    for (int i = 0; i < 9; ++i) {
        if (IsKeyPressed(KEY_ONE + i)) director_.goToScene(i + 1);
    }
    if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD)) {
        director_.tempo().setSpeed(director_.tempo().speed() + 0.25f);
    }
    if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT)) {
        director_.tempo().setSpeed(std::max(0.5f, director_.tempo().speed() - 0.25f));
    }
}

void App::drawHud() {
    if (config_.exportMode) return;
    DrawText(TextFormat("Scene %d/%d  |  %.1fx", director_.currentIndex() + 1,
                        director_.sceneCount(), director_.tempo().speed()),
             12, 10, 12, palette::WithAlpha(palette::ArchiveMuted, 0.75f));
    DrawText("[Space] export  [S] shot  [R] restart  [P] pause  [0-9] jump  +/- tempo",
             12, config_.height - 24, 10, palette::WithAlpha(palette::ArchiveMuted, 0.55f));
    if (exporter_.enabled()) {
        DrawText(TextFormat("EXPORT %d", exporter_.frameIndex()),
                 config_.width - 100, 10, 12, palette::AlertYellow);
    }
}

void App::drawSubtitles() {
    if (!config_.subtitles) return;

    const char* cue = nullptr;
    for (int i = 0; i < kNarrationBeatCount; ++i) {
        if (kNarrationBeats[i].sceneIndex == director_.currentIndex() &&
            kNarrationBeats[i].timeSeconds <= director_.sceneTime()) {
            cue = kNarrationBeats[i].cue;
        }
    }
    if (!cue) return;

    constexpr int boxX = 18;
    constexpr int boxY = 382;
    constexpr int boxW = 234;
    constexpr int fontSize = 5;
    DrawRectangle(boxX, boxY, boxW, 24, palette::WithAlpha(palette::ArchiveGraphite, 0.84f));
    DrawRectangleLines(boxX, boxY, boxW, 24, palette::WithAlpha(palette::ArchiveMuted, 0.45f));

    const int len = static_cast<int>(std::strlen(cue));
    if (len <= 42) {
        const int tw = MeasureText(cue, fontSize);
        DrawText(cue, boxX + (boxW - tw) / 2, boxY + 9, fontSize,
                 palette::WithAlpha(palette::ArchiveText, 0.95f));
        return;
    }

    int split = std::min(len, 40);
    while (split > 18 && cue[split] != ' ') --split;
    if (split <= 18) split = std::min(len, 40);

    char line1[64] = {};
    char line2[96] = {};
    std::snprintf(line1, sizeof(line1), "%.*s", split, cue);
    std::snprintf(line2, sizeof(line2), "%s", cue + split + (cue[split] == ' ' ? 1 : 0));
    DrawText(line1, boxX + 8, boxY + 5, fontSize, palette::WithAlpha(palette::ArchiveText, 0.95f));
    DrawText(line2, boxX + 8, boxY + 14, fontSize, palette::WithAlpha(palette::ArchiveText, 0.95f));
}

void App::run() {
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(config_.width, config_.height,
               "FOUNDERCORE — Tech History Museum Terminal [9:16]");
    SetTargetFPS(config_.targetFps);

    canvas_.init(config_.width, config_.height);
    director_.start();
    if (config_.exportMode) exporter_.setEnabled(true);

    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();
        runTime_ += dt;
        life::tick(dt);
        life::setMicroDetailActive(director_.isPaused());

        handleInput();
        director_.update(dt);

        BeginDrawing();
        ClearBackground(BLACK);

        canvas_.beginDraw();
        ClearBackground(palette::ArchiveDark);
        director_.draw();
        drawSubtitles();
        canvas_.endDraw();

        crt_.draw(config_.width, config_.height, runTime_);
        drawHud();
        EndDrawing();

        exporter_.update(dt, director_.isFinished());
    }
}
