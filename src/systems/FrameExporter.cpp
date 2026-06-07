#include "systems/FrameExporter.hpp"
#include "raylib.h"
#include <filesystem>
#include <cstdio>

namespace fs = std::filesystem;

void FrameExporter::ensureDir() const {
    fs::create_directories(outputDir_);
}

void FrameExporter::saveFrame() {
    ensureDir();
    char path[512];
    std::snprintf(path, sizeof(path), "%s/frame_%06d.png", outputDir_.c_str(), frameIndex_ + 1);
    TakeScreenshot(path);
    frameIndex_++;
}

void FrameExporter::update(float dt, bool episodeFinished) {
    if (!enabled_) return;
    accumulator_ += dt;
    const float interval = 1.0f / fps_;
    while (accumulator_ >= interval) {
        saveFrame();
        accumulator_ -= interval;
    }
    if (episodeFinished) enabled_ = false;
}
