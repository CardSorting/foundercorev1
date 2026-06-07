#pragma once

#include "core/SceneDirector.hpp"
#include "render/PixelCanvas.hpp"
#include "render/CRTOverlay.hpp"
#include "render/ResolutionManager.hpp"
#include "render/TextOverlayRenderer.hpp"
#include "render/SpriteMuseum.hpp"
#include "systems/FrameExporter.hpp"
#include "core/TempoController.hpp"
#include <string>

struct AppConfig {
    int width = 960;   // Default to 16:9 preview
    int height = 540;
    int targetFps = 60;
    bool exportMode = false;
    bool attractLoop = true;
    bool subtitles = true;
    float tempoSpeed = 1.0f;
    std::string exportDir = "export/frames";
    float exportFps = 30.0f;
    ExportLayout initialExportLayout = ExportLayout::Horizontal;
};

class App {
public:
    explicit App(const AppConfig& config);
    ~App();

    void run();

private:
    void handleInput();
    void drawHud();
    void drawSubtitles();

    AppConfig config_;
    ResolutionManager res_;
    PixelCanvas canvas_;
    CRTOverlay crt_;
    TextOverlayRenderer textRenderer_;
    SpriteMuseum museum_;
    SceneDirector director_;
    FrameExporter exporter_;
    float runTime_ = 0.0f;
};
