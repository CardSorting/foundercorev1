#include "render/CRTOverlay.hpp"
#include "render/Palette.hpp"
#include "core/Motion.hpp"

void CRTOverlay::draw(int screenW, int screenH, float time) const {
    // 1. BROADCAST SCANLINES (Sacredly Disciplined Modulation)
    for (int y = 0; y < screenH; y += 2) {
        const float scanMod = 0.07f + 0.05f * std::sin(time * 0.4f + y * 0.08f);
        DrawLine(0, y, screenW, y, palette::WithAlpha(BLACK, scanMod));
    }

    // 2. PHOSPHOR PERSISTENCE & SUBPIXEL GLOW (Electrically Alive)
    for (int x = 0; x < screenW; x += 4) {
        const float phosphorX = 0.025f + 0.015f * std::sin(time * 0.7f + x * 0.04f);
        DrawLine(x, 0, x, screenH, palette::WithAlpha(palette::PhosphorGlow, phosphorX));
    }

    // 3. ANALOG BLOOM & SIGNAL INSTABILITY
    const float signalNoise = (std::sin(time * 60.0f) > 0.98f) ? 0.04f : 0.0f;
    DrawRectangleGradientV(0, 0, screenW, 64, palette::WithAlpha(palette::PhosphorGlow, 0.06f + signalNoise), palette::WithAlpha(palette::PhosphorGlow, 0.0f));
    DrawRectangleGradientV(0, screenH - 64, screenW, 64, palette::WithAlpha(palette::PhosphorGlow, 0.0f), palette::WithAlpha(palette::PhosphorGlow, 0.06f + signalNoise));

    // 4. ELECTRICAL FLICKER (Synchronized Pulse Distortion)
    const float flicker = std::sin(time * 140.0f);
    if (flicker > 0.99f) {
        DrawRectangle(0, 0, screenW, screenH, palette::WithAlpha(WHITE, 0.05f));
    }

    // 5. TERMINAL AFTERIMAGE / BURN-IN (Historical Persistence)
    const float afterimage = 0.012f + 0.004f * std::cos(time * 0.08f);
    DrawRectangle(30, 30, 60, 2, palette::WithAlpha(palette::ArchiveMuted, afterimage));
    DrawRectangle(screenW - 90, screenH - 40, 60, 2, palette::WithAlpha(palette::ArchiveMuted, afterimage));

    // 6. ELECTRON BEAM SCAN (Historical Scanning Instrument)
    const float beamY = motion::loop(time * 0.1f, 1.0f) * screenH;
    DrawRectangle(0, static_cast<int>(beamY), screenW, 2,
                  palette::WithAlpha(palette::SignalWhite, 0.08f));
    
    const float beamX = motion::loop(time * 0.06f, 1.0f) * screenW;
    DrawRectangle(static_cast<int>(beamX), 0, 1, screenH,
                  palette::WithAlpha(palette::ResearchBlue, 0.04f));

    // 7. INSTITUTIONAL VIGNETTE (Vertical Monumentalism)
    DrawRectangleGradientH(0, 0, 48, screenH, palette::WithAlpha(BLACK, 0.45f), palette::WithAlpha(BLACK, 0.0f));
    DrawRectangleGradientH(screenW - 48, 0, 48, screenH, palette::WithAlpha(BLACK, 0.0f), palette::WithAlpha(BLACK, 0.45f));
}
