#pragma once
// 9:16 portrait virtual canvas — 270×480 internal, upscale to 1080×1920.

#include "raylib.h"
#include <cmath>

namespace px {
    constexpr int VW = 270;
    constexpr int VH = 480;

    inline int snap(float v) { return static_cast<int>(std::lround(v)); }
    inline Vector2 v(float x, float y) { return {static_cast<float>(snap(x)), static_cast<float>(snap(y))}; }
    inline Vector2 v(int x, int y) { return {static_cast<float>(x), static_cast<float>(y)}; }
}

class PixelCanvas {
public:
    PixelCanvas() = default;
    ~PixelCanvas();

    void init(int screenW, int screenH);
    void shutdown();

    void beginDraw();
    void endDraw();

    int screenWidth() const { return screenW_; }
    int screenHeight() const { return screenH_; }
    int virtWidth() const { return px::VW; }
    int virtHeight() const { return px::VH; }
    float scale() const { return scale_; }

private:
    RenderTexture2D target_{};
    int screenW_ = 1080;
    int screenH_ = 1920;
    float scale_ = 4.0f;
    bool ready_ = false;
};
