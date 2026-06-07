#include "render/CRTOverlay.hpp"
#include "render/Palette.hpp"
#include "core/Motion.hpp"

void CRTOverlay::draw(int screenW, int screenH, float time) const {
    // 1. BROADCAST SCANLINES (Subtle modulation)
    for (int y = 0; y < screenH; y += 2) {
        const float scanMod = 0.08f + 0.04f * std::sin(time * 0.5f + y * 0.1f);
        DrawLine(0, y, screenW, y, palette::WithAlpha(BLACK, scanMod));
    }

    // 2. PHOSPHOR SUBPIXEL GRID (Vertical shimmer)
    for (int x = 0; x < screenW; x += 4) {
        const float phosphorX = 0.02f + 0.01f * std::sin(time * 0.8f + x * 0.05f);
        DrawLine(x, 0, x, screenH, palette::WithAlpha(palette::PhosphorGlow, phosphorX));
    }

    // 3. ELECTRON BEAM SWEEP (Horizontal & Vertical)
    const float beamY = motion::loop(time * 0.12f, 1.0f) * screenH;
    DrawRectangle(0, static_cast<int>(beamY), screenW, 1,
                  palette::WithAlpha(palette::SignalWhite, 0.06f));
    
    const float beamX = motion::loop(time * 0.08f, 1.0f) * screenW;
    DrawRectangle(static_cast<int>(beamX), 0, 1, screenH,
                  palette::WithAlpha(palette::ResearchBlue, 0.03f));

    // 4. CRT JITTER / SIGNAL DRIFT (Microscopic)
    const float jitter = std::sin(time * 100.0f) * 0.5f;
    if (jitter > 0.4f) {
        DrawRectangle(0, static_cast<int>(motion::loop(time * 0.4f, 1.0f) * screenH), screenW, 1,
                      palette::WithAlpha(palette::SignalWhite, 0.05f));
    }

    // 5. EDITORIAL VIGNETTE (Institutional focus)
    // Darken corners to push eye toward the central vertical band
    DrawRectangleGradientV(0, 0, screenW, 24, palette::WithAlpha(BLACK, 0.4f), palette::WithAlpha(BLACK, 0.0f));
    DrawRectangleGradientV(0, screenH - 24, screenW, 24, palette::WithAlpha(BLACK, 0.0f), palette::WithAlpha(BLACK, 0.4f));
    
    DrawRectangleGradientH(0, 0, 32, screenH, palette::WithAlpha(BLACK, 0.3f), palette::WithAlpha(BLACK, 0.0f));
    DrawRectangleGradientH(screenW - 32, 0, 32, screenH, palette::WithAlpha(BLACK, 0.0f), palette::WithAlpha(BLACK, 0.3f));

    // 6. GLOBAL PHOSPHOR HUM (Atmospheric)
    const float hum = 0.01f + 0.005f * std::sin(time * 12.0f);
    DrawRectangle(0, 0, screenW, screenH, palette::WithAlpha(palette::PhosphorGlow, hum));
}
