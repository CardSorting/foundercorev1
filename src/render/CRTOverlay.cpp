#include "render/CRTOverlay.hpp"
#include "render/Palette.hpp"
#include "core/Motion.hpp"

void CRTOverlay::draw(int screenW, int screenH, float time) const {
    // Horizontal scanlines — every 4 screen pixels
    for (int y = 0; y < screenH; y += 4) {
        DrawLine(0, y, screenW, y, palette::WithAlpha(BLACK, 0.12f));
    }

    // Slow moving scan beam
    const float beamY = motion::loop(time * 0.15f, 1.0f) * screenH;
    DrawRectangle(0, static_cast<int>(beamY), screenW, 2,
                  palette::WithAlpha(WHITE, 0.04f));

    // Vignette corners
    DrawRectangle(0, 0, screenW, 8, palette::WithAlpha(BLACK, 0.25f));
    DrawRectangle(0, screenH - 8, screenW, 8, palette::WithAlpha(BLACK, 0.25f));
}
