#pragma once

#include "raylib.h"
#include <vector>
#include <string>

enum class PreviewMode {
    Tiny,       // 480x270 (Internal 240x135, 2x)
    Compact,    // 640x360 (Internal 320x180, 2x)
    Default,    // 960x540 (Internal 480x270, 2x)
    Export      // 1920x1080 (Horizontal), 1080x1080 (Square), 1080x1920 (Vertical)
};

enum class ExportLayout {
    Horizontal,
    Square,
    Vertical
};

class ResolutionManager {
public:
    ResolutionManager();

    void init(bool exportMode);
    void update();
    
    // Toggles
    void setMode(PreviewMode mode);
    void setExportLayout(ExportLayout layout);
    void toggleSafeZones() { showSafeZones_ = !showSafeZones_; }
    void toggleDebugOverlays() { showDebug_ = !showDebug_; }
    void toggleFastIteration() { fastIteration_ = !fastIteration_; }
    void toggleSpriteMuseum() { spriteMuseum_ = !spriteMuseum_; }

    // Getters
    int screenWidth() const { return screenW_; }
    int screenHeight() const { return screenH_; }
    float renderScale() const { return renderScale_; }
    
    bool isExportMode() const { return exportMode_; }
    bool isFastIteration() const { return fastIteration_; }
    bool isSafeZonesVisible() const { return showSafeZones_; }
    bool isDebugVisible() const { return showDebug_; }
    bool isSpriteMuseumActive() const { return spriteMuseum_; }

    void drawOverlays(int activeBeat, int sceneIndex, float sceneTime, float fps);

private:
    void applyResolution();
    void drawSafeZones();
    void drawGrid();
    void drawDebugInfo(int activeBeat, int sceneIndex, float sceneTime, float fps);

    PreviewMode mode_ = PreviewMode::Compact;
    ExportLayout exportLayout_ = ExportLayout::Horizontal;
    bool exportMode_ = false;
    
    int screenW_ = 640;
    int screenH_ = 360;
    float renderScale_ = 2.0f;

    bool showSafeZones_ = false;
    bool showDebug_ = false;
    bool fastIteration_ = true;
    bool spriteMuseum_ = false;
};
