#include "render/CRTOverlay.hpp"
#include "render/Palette.hpp"
#include "core/Motion.hpp"

void CRTOverlay::draw(int screenW, int screenH, float time) const {
    // Mobile terminal scanlines: horizontal CRT texture plus vertical phone-column shimmer.
    for (int y = 0; y < screenH; y += 4) {
        DrawLine(0, y, screenW, y, palette::WithAlpha(BLACK, 0.12f));
    }
    for (int x = 0; x < screenW; x += 16) {
        DrawLine(x, 0, x, screenH, palette::WithAlpha(WHITE, 0.025f));
    }

    // Slow moving scan beam
    const float beamY = motion::loop(time * 0.15f, 1.0f) * screenH;
    DrawRectangle(0, static_cast<int>(beamY), screenW, 2,
                  palette::WithAlpha(WHITE, 0.04f));
    const float beamX = motion::loop(time * 0.06f, 1.0f) * screenW;
    DrawRectangle(static_cast<int>(beamX), 0, 2, screenH,
                  palette::WithAlpha(palette::ResearchBlue, 0.025f));

    // Platform-safe vignette: edges recede, center vertical band stays readable.
    DrawRectangle(0, 0, screenW, 8, palette::WithAlpha(BLACK, 0.25f));
    DrawRectangle(0, screenH - 8, screenW, 8, palette::WithAlpha(BLACK, 0.25f));
    DrawRectangle(0, 0, 18, screenH, palette::WithAlpha(BLACK, 0.18f));
    DrawRectangle(screenW - 18, 0, 18, screenH, palette::WithAlpha(BLACK, 0.18f));
}
