#include "render/PixelCanvas.hpp"

namespace px {
    int VW = 270;
    int VH = 480;
}

PixelCanvas::~PixelCanvas() { shutdown(); }

void PixelCanvas::init(int screenW, int screenH) {
    if (ready_) shutdown();
    screenW_ = screenW;
    screenH_ = screenH;
    
    // Virtual resolution is now set before init via px::VW/VH
    scale_ = static_cast<float>(screenW_) / static_cast<float>(px::VW);

    target_ = LoadRenderTexture(px::VW, px::VH);
    SetTextureFilter(target_.texture, TEXTURE_FILTER_POINT);
    ready_ = true;
}

void PixelCanvas::shutdown() {
    if (ready_) {
        UnloadRenderTexture(target_);
        ready_ = false;
    }
}

void PixelCanvas::beginDraw() {
    BeginTextureMode(target_);
}

void PixelCanvas::endDraw() {
    EndTextureMode();

    // Nearest-neighbor upscale — crisp pixel art at 1080×1920 (9:16)
    const Rectangle src = {0, 0, static_cast<float>(px::VW), -static_cast<float>(px::VH)};
    const Rectangle dst = {0, 0, static_cast<float>(screenW_), static_cast<float>(screenH_)};
    DrawTexturePro(target_.texture, src, dst, {0, 0}, 0.0f, WHITE);
}
