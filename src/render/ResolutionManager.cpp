#include "render/ResolutionManager.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include <cstdio>

ResolutionManager::ResolutionManager() {
    mode_ = PreviewMode::Pocket;
}

void ResolutionManager::init(bool exportMode) {
    exportMode_ = exportMode;
    if (exportMode_) {
        mode_ = PreviewMode::Large;
        fastIteration_ = false;
    }
    applyResolution();
}

void ResolutionManager::update() {
    if (IsKeyPressed(KEY_F1)) setMode(PreviewMode::Pocket);
    if (IsKeyPressed(KEY_F2)) setMode(PreviewMode::Small);
    if (IsKeyPressed(KEY_F3)) setMode(PreviewMode::Large);
    if (IsKeyPressed(KEY_F4)) setMode(PreviewMode::Raw);
    
    if (IsKeyPressed(KEY_TAB)) toggleSafeZones();
    if (IsKeyPressed(KEY_F5)) { // Move debug to F5
        toggleDebugOverlays();
        toggleFastIteration();
    }
    if (IsKeyPressed(KEY_F6)) toggleSpriteMuseum();
}

void ResolutionManager::setMode(PreviewMode mode) {
    if (exportMode_) return;
    mode_ = mode;
    applyResolution();
}

void ResolutionManager::applyResolution() {
    switch (mode_) {
        case PreviewMode::Pocket:
            px::VW = 120;
            px::VH = 213;
            screenW_ = 240;
            screenH_ = 426;
            renderScale_ = 2.0f;
            break;
        case PreviewMode::Raw:
            px::VW = 270;
            px::VH = 480;
            screenW_ = 270;
            screenH_ = 480;
            renderScale_ = 1.0f;
            break;
        case PreviewMode::Small:
            px::VW = 270;
            px::VH = 480;
            screenW_ = 540;
            screenH_ = 960;
            renderScale_ = 2.0f;
            break;
        case PreviewMode::Large:
            px::VW = 270;
            px::VH = 480;
            screenW_ = 1080;
            screenH_ = 1920;
            renderScale_ = 4.0f;
            break;
    }

    if (!exportMode_) {
        SetWindowSize(screenW_, screenH_);
        int monitor = GetCurrentMonitor();
        SetWindowPosition((GetMonitorWidth(monitor) - screenW_) / 2, (GetMonitorHeight(monitor) - screenH_) / 2);
    }
}

void ResolutionManager::drawOverlays(int activeBeat, int sceneIndex, float sceneTime, float fps) {
    if (showSafeZones_) drawSafeZones();
    if (showDebug_) {
        drawGrid();
        drawDebugInfo(activeBeat, sceneIndex, sceneTime, fps);
    }
}

void ResolutionManager::drawSafeZones() {
    // TikTok/Shorts UI areas
    DrawRectangle(0, screenH_ - (screenH_ * 0.15f), screenW_, screenH_ * 0.15f, palette::WithAlpha(RED, 0.2f));
    DrawRectangle(screenW_ - (screenW_ * 0.15f), screenH_ * 0.2f, screenW_ * 0.15f, screenH_ * 0.6f, palette::WithAlpha(RED, 0.2f));
    DrawRectangle(0, 0, screenW_, screenH_ * 0.1f, palette::WithAlpha(RED, 0.2f));
    DrawText("SAFE ZONE", 10, screenH_ / 2, 10, RED);
}

void ResolutionManager::drawGrid() {
    const Color gridColor = palette::WithAlpha(palette::ArchiveMuted, 0.2f);
    for (int i = 0; i <= 10; ++i) {
        int x = (screenW_ * i) / 10;
        DrawLine(x, 0, x, screenH_, gridColor);
        int y = (screenH_ * i) / 10;
        DrawLine(0, y, screenW_, y, gridColor);
    }
}

void ResolutionManager::drawDebugInfo(int activeBeat, int sceneIndex, float sceneTime, float fps) {
    const int fontSize = (mode_ == PreviewMode::Pocket) ? 10 : 20;
    const int spacing = (mode_ == PreviewMode::Pocket) ? 12 : 25;
    const Color textColor = palette::AlertYellow;
    
    char buffer[256];
    std::snprintf(buffer, sizeof(buffer), "FPS: %.1f", fps);
    DrawText(buffer, 10, 40, fontSize, textColor);
    
    std::snprintf(buffer, sizeof(buffer), "BEAT: %d", activeBeat);
    DrawText(buffer, 10, 40 + spacing, fontSize, textColor);
    
    std::snprintf(buffer, sizeof(buffer), "SCENE: %d (%.2fs)", sceneIndex + 1, sceneTime);
    DrawText(buffer, 10, 40 + spacing * 2, fontSize, textColor);

    const char* modeStr = "UNKNOWN";
    switch (mode_) {
        case PreviewMode::Pocket: modeStr = "POCKET (120x213 @ 2x)"; break;
        case PreviewMode::Small: modeStr = "SMALL (270x480 @ 2x)"; break;
        case PreviewMode::Large: modeStr = "LARGE (270x480 @ 4x)"; break;
        case PreviewMode::Raw: modeStr = "RAW (270x480 @ 1x)"; break;
    }
    std::snprintf(buffer, sizeof(buffer), "MODE: %s", modeStr);
    DrawText(buffer, 10, 40 + spacing * 3, fontSize, textColor);
}
