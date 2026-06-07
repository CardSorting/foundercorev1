#include "render/ResolutionManager.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include <cstdio>

ResolutionManager::ResolutionManager() {
    mode_ = PreviewMode::Arcade;
}

void ResolutionManager::init(bool exportMode) {
    exportMode_ = exportMode;
    if (exportMode_) {
        mode_ = PreviewMode::Export;
        fastIteration_ = false;
    }
    applyResolution();
}

void ResolutionManager::update() {
    if (IsKeyPressed(KEY_F1)) setMode(PreviewMode::Compact);
    if (IsKeyPressed(KEY_F2)) setMode(PreviewMode::Arcade);
    if (IsKeyPressed(KEY_F3)) setMode(PreviewMode::Export);
    if (IsKeyPressed(KEY_F4)) setMode(PreviewMode::Raw);
    
    if (IsKeyPressed(KEY_TAB)) toggleSafeZones();
    if (IsKeyPressed(KEY_F5)) {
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
        case PreviewMode::Compact:
            px::VW = 240;
            px::VH = 180;
            screenW_ = 480;
            screenH_ = 360;
            renderScale_ = 2.0f;
            break;
        case PreviewMode::Arcade:
            px::VW = 320;
            px::VH = 240;
            screenW_ = 640;
            screenH_ = 480;
            renderScale_ = 2.0f;
            break;
        case PreviewMode::Raw:
            px::VW = 320;
            px::VH = 240;
            screenW_ = 320;
            screenH_ = 240;
            renderScale_ = 1.0f;
            break;
        case PreviewMode::Export:
            px::VW = 320;
            px::VH = 240;
            screenW_ = 1440;
            screenH_ = 1080;
            renderScale_ = 4.5f;
            break;
        case PreviewMode::ExportHQ:
            px::VW = 320;
            px::VH = 240;
            screenW_ = 1920;
            screenH_ = 1440;
            renderScale_ = 6.0f;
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
    // 4:3 Arcade Bands
    // TOP BAND (0-15%)
    DrawRectangle(0, 0, screenW_, screenH_ * 0.15f, palette::WithAlpha(BLUE, 0.15f));
    DrawText("TOP BAND (HEADLINE)", 5, 5, 10, BLUE);

    // CENTER FIELD (15-78%)
    DrawRectangle(0, screenH_ * 0.15f, screenW_, screenH_ * 0.63f, palette::WithAlpha(GREEN, 0.1f));
    DrawText("CENTER FIELD (STORY)", 5, screenH_ * 0.15f + 5, 10, GREEN);

    // LOWER BAND (78-100%)
    DrawRectangle(0, screenH_ * 0.78f, screenW_, screenH_ * 0.22f, palette::WithAlpha(RED, 0.15f));
    DrawText("LOWER BAND (SYSTEMS)", 5, screenH_ * 0.78f + 5, 10, RED);
}

void ResolutionManager::drawGrid() {
    const Color gridColor = palette::WithAlpha(palette::ArchiveMuted, 0.2f);
    // 10x10 grid is fine for 4:3 too
    for (int i = 0; i <= 10; ++i) {
        int x = (screenW_ * i) / 10;
        DrawLine(x, 0, x, screenH_, gridColor);
        int y = (screenH_ * i) / 10;
        DrawLine(0, y, screenW_, y, gridColor);
    }
}

void ResolutionManager::drawDebugInfo(int activeBeat, int sceneIndex, float sceneTime, float fps) {
    const int fontSize = (mode_ == PreviewMode::Compact) ? 10 : 20;
    const int spacing = (mode_ == PreviewMode::Compact) ? 12 : 25;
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
        case PreviewMode::Compact: modeStr = "COMPACT (240x180 @ 2x)"; break;
        case PreviewMode::Arcade: modeStr = "ARCADE (320x240 @ 2x)"; break;
        case PreviewMode::Export: modeStr = "EXPORT (320x240 @ 4.5x)"; break;
        case PreviewMode::ExportHQ: modeStr = "EXPORT HQ (320x240 @ 6x)"; break;
        case PreviewMode::Raw: modeStr = "RAW (320x240 @ 1x)"; break;
    }
    std::snprintf(buffer, sizeof(buffer), "MODE: %s", modeStr);
    DrawText(buffer, 10, 40 + spacing * 3, fontSize, textColor);
}
