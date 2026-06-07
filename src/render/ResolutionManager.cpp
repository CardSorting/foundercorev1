#include "render/ResolutionManager.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include <cstdio>

ResolutionManager::ResolutionManager() {
    mode_ = PreviewMode::Compact;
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
    if (IsKeyPressed(KEY_F1)) setMode(PreviewMode::Tiny);
    if (IsKeyPressed(KEY_F2)) setMode(PreviewMode::Compact);
    if (IsKeyPressed(KEY_F3)) setMode(PreviewMode::Default);
    if (IsKeyPressed(KEY_F4)) {
        if (mode_ == PreviewMode::Export) {
            if (exportLayout_ == ExportLayout::Horizontal) exportLayout_ = ExportLayout::Square;
            else if (exportLayout_ == ExportLayout::Square) exportLayout_ = ExportLayout::Vertical;
            else exportLayout_ = ExportLayout::Horizontal;
        } else {
            setMode(PreviewMode::Export);
        }
        applyResolution();
    }
    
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

void ResolutionManager::setExportLayout(ExportLayout layout) {
    exportLayout_ = layout;
    if (mode_ == PreviewMode::Export) applyResolution();
}

void ResolutionManager::applyResolution() {
    switch (mode_) {
        case PreviewMode::Tiny:
            px::VW = 240; px::VH = 135;
            screenW_ = 480; screenH_ = 270;
            renderScale_ = 2.0f;
            break;
        case PreviewMode::Compact:
            px::VW = 320; px::VH = 180;
            screenW_ = 640; screenH_ = 360;
            renderScale_ = 2.0f;
            break;
        case PreviewMode::Default:
            px::VW = 480; px::VH = 270;
            screenW_ = 960; screenH_ = 540;
            renderScale_ = 2.0f;
            break;
        case PreviewMode::Export:
            if (exportLayout_ == ExportLayout::Horizontal) {
                px::VW = 480; px::VH = 270;
                screenW_ = 1920; screenH_ = 1080;
                renderScale_ = 4.0f;
            } else if (exportLayout_ == ExportLayout::Square) {
                px::VW = 270; px::VH = 270;
                screenW_ = 1080; screenH_ = 1080;
                renderScale_ = 4.0f;
            } else {
                px::VW = 270; px::VH = 480;
                screenW_ = 1080; screenH_ = 1920;
                renderScale_ = 4.0f;
            }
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
    // Composition Bands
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
    for (int i = 0; i <= 12; ++i) {
        int x = (screenW_ * i) / 12;
        DrawLine(x, 0, x, screenH_, gridColor);
        int y = (screenH_ * i) / 12;
        DrawLine(0, y, screenW_, y, gridColor);
    }
}

void ResolutionManager::drawDebugInfo(int activeBeat, int sceneIndex, float sceneTime, float fps) {
    const int fontSize = (mode_ == PreviewMode::Tiny) ? 10 : 20;
    const int spacing = (mode_ == PreviewMode::Tiny) ? 12 : 25;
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
        case PreviewMode::Tiny: modeStr = "TINY (240x135 @ 2x)"; break;
        case PreviewMode::Compact: modeStr = "COMPACT (320x180 @ 2x)"; break;
        case PreviewMode::Default: modeStr = "DEFAULT (480x270 @ 2x)"; break;
        case PreviewMode::Export:
            if (exportLayout_ == ExportLayout::Horizontal) modeStr = "EXPORT HORIZ (1920x1080)";
            else if (exportLayout_ == ExportLayout::Square) modeStr = "EXPORT SQUARE (1080x1080)";
            else modeStr = "EXPORT VERT (1080x1920)";
            break;
    }
    std::snprintf(buffer, sizeof(buffer), "MODE: %s", modeStr);
    DrawText(buffer, 10, 40 + spacing * 3, fontSize, textColor);
}
