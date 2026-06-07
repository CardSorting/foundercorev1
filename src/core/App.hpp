#pragma once

#include "core/SceneDirector.hpp"
#include "render/PixelCanvas.hpp"
#include "render/CRTOverlay.hpp"
#include "systems/FrameExporter.hpp"
#include "core/TempoController.hpp"
#include <string>

struct AppConfig {
    int width = 1080;
    int height = 1920;
    int targetFps = 60;
    bool exportMode = false;
    bool attractLoop = true;
    bool subtitles = false;
    float tempoSpeed = 1.0f;
    std::string exportDir = "export/frames";
    float exportFps = 30.0f;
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
    PixelCanvas canvas_;
    CRTOverlay crt_;
    SceneDirector director_;
    FrameExporter exporter_;
    float runTime_ = 0.0f;
};
