#pragma once

#include "raylib.h"
#include <vector>
#include <string>

enum class PreviewMode {
    Pocket,     // 240x426 (Internal 120x213, 2x)
    Small,      // 540x960 (Internal 270x480, 2x)
    Large,      // 1080x1920 (Internal 270x480, 4x)
    Raw         // 270x480 (Internal 270x480, 1x)
};

class ResolutionManager {
public:
    ResolutionManager();

    void init(bool exportMode);
    void update();
    
    // Toggles
    void setMode(PreviewMode mode);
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

    PreviewMode mode_ = PreviewMode::Pocket;
    bool exportMode_ = false;
    
    int screenW_ = 240;
    int screenH_ = 426;
    float renderScale_ = 2.0f;

    bool showSafeZones_ = false;
    bool showDebug_ = false;
    bool fastIteration_ = true;
    bool spriteMuseum_ = false;
};
