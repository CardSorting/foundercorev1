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
    res_.update();
    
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
    
    // Use high-res text for HUD
    const Color hudColor = palette::WithAlpha(palette::ArchiveMuted, 0.75f);
    textRenderer_.drawStatus(TextFormat("Scene %d/%d  |  %.1fx", director_.currentIndex() + 1,
                        director_.sceneCount(), director_.tempo().speed()),
             12, 10, hudColor);
             
    textRenderer_.drawStatus("[Space] export  [S] shot  [R] restart  [P] pause  [F1-F3] view  [F4] export size",
             12, res_.screenHeight() - 24, palette::WithAlpha(palette::ArchiveMuted, 0.55f));
             
    if (exporter_.enabled()) {
        textRenderer_.drawStatus(TextFormat("EXPORT %d", exporter_.frameIndex()),
                 res_.screenWidth() - 100, 10, palette::AlertYellow);
    }

    res_.drawOverlays(director_.currentIndex(), director_.currentIndex(), director_.sceneTime(), GetFPS());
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

    textRenderer_.drawSubtitle(cue, res_.screenWidth(), res_.screenHeight());
}

void App::run() {
    SetConfigFlags(FLAG_VSYNC_HINT);

    // Initial window size
    InitWindow(config_.width, config_.height,
               "FOUNDERCORE — Tech History Museum Terminal [16:9]");

    res_.init(config_.exportMode);
    res_.setExportLayout(config_.initialExportLayout);
    SetTargetFPS(config_.targetFps);

    canvas_.init(res_.screenWidth(), res_.screenHeight());
    director_.start();
    if (config_.exportMode) exporter_.setEnabled(true);

    while (!WindowShouldClose()) {
        // Deterministic timestep for export, real-time for preview
        float dt = GetFrameTime();
        if (exporter_.enabled()) {
            dt = 1.0f / config_.exportFps;
        }

        runTime_ += dt;
        life::tick(dt);
        life::setMicroDetailActive(director_.isPaused());

        handleInput();
        
        // Re-init canvas if screen resolution changed in ResManager
        if (canvas_.screenWidth() != res_.screenWidth() || canvas_.screenHeight() != res_.screenHeight()) {
            canvas_.init(res_.screenWidth(), res_.screenHeight());
        }

        if (res_.isSpriteMuseumActive()) {
            museum_.update();
            BeginDrawing();
            ClearBackground(BLACK);
            canvas_.beginDraw();
            museum_.draw(runTime_);
            canvas_.endDraw();
            
            drawHud();
            EndDrawing();
            continue;
        }

        director_.update(dt);

        BeginDrawing();
        ClearBackground(BLACK);

        canvas_.beginDraw();
        ClearBackground(palette::ArchiveDark);
        director_.draw();
        // Subtitles used to be in pixel canvas, but user wants high-res text overlay layer.
        // If we want high-res, they should be drawn OUTSIDE beginDraw/endDraw.
        canvas_.endDraw();

        // 540x960 text overlay layer
        if (!res_.isFastIteration()) {
            crt_.draw(res_.screenWidth(), res_.screenHeight(), runTime_);
        }
        
        drawSubtitles();
        drawHud();
        EndDrawing();

        exporter_.update(dt, director_.isFinished());
    }
}
