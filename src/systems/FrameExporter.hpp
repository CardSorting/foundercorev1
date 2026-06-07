#pragma once
// PNG sequence export for video assembly — fixed timestep, frame_000001.png format.

#include <string>

class FrameExporter {
public:
    void setOutputDir(const std::string& dir) { outputDir_ = dir; }
    void setFps(float fps) { fps_ = fps; }
    void setEnabled(bool e) { enabled_ = e; if (e) frameIndex_ = 0; }

    bool enabled() const { return enabled_; }
    int frameIndex() const { return frameIndex_; }

    void ensureDir() const;
    void update(float dt, bool episodeFinished);

private:
    void saveFrame();

    std::string outputDir_ = "export/frames";
    float fps_ = 30.0f;
    float accumulator_ = 0.0f;
    int frameIndex_ = 0;
    bool enabled_ = false;
};
