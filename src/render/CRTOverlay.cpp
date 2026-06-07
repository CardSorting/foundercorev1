#include "render/CRTOverlay.hpp"
#include "render/Palette.hpp"
#include "core/Motion.hpp"

void CRTOverlay::draw(int screenW, int screenH, float time) const {
    // 1. BROADCAST SCANLINES (Subtle modulation + Vertical Burn-in)
    for (int y = 0; y < screenH; y += 2) {
        const float scanMod = 0.08f + 0.04f * std::sin(time * 0.5f + y * 0.1f);
        DrawLine(0, y, screenW, y, palette::WithAlpha(BLACK, scanMod));
    }

    // 2. PHOSPHOR PERSISTENCE & SUBPIXEL GLOW
    for (int x = 0; x < screenW; x += 4) {
        const float phosphorX = 0.02f + 0.01f * std::sin(time * 0.8f + x * 0.05f);
        DrawLine(x, 0, x, screenH, palette::WithAlpha(palette::PhosphorGlow, phosphorX));
    }

    // 3. ANALOG BLOOM & SIGNAL DECAY (Central Monolith focus)
    DrawRectangleGradientV(0, 0, screenW, 48, palette::WithAlpha(palette::PhosphorGlow, 0.05f), palette::WithAlpha(palette::PhosphorGlow, 0.0f));
    DrawRectangleGradientV(0, screenH - 48, screenW, 48, palette::WithAlpha(palette::PhosphorGlow, 0.0f), palette::WithAlpha(palette::PhosphorGlow, 0.05f));

    // 4. ELECTRICAL INSTABILITY (Synchronized Flicker during impact moments)
    const float instability = std::sin(time * 120.0f);
    if (instability > 0.98f) {
        DrawRectangle(0, 0, screenW, screenH, palette::WithAlpha(WHITE, 0.03f));
    }

    // 5. ELECTRON BEAM SWEEP (Horizontal & Vertical)
    const float beamY = motion::loop(time * 0.12f, 1.0f) * screenH;
    DrawRectangle(0, static_cast<int>(beamY), screenW, 1,
                  palette::WithAlpha(palette::SignalWhite, 0.06f));
    
    const float beamX = motion::loop(time * 0.08f, 1.0f) * screenW;
    DrawRectangle(static_cast<int>(beamX), 0, 1, screenH,
                  palette::WithAlpha(palette::ResearchBlue, 0.03f));

    // 6. EDITORIAL VIGNETTE (Institutional focus)
    DrawRectangleGradientV(0, 0, screenW, 32, palette::WithAlpha(BLACK, 0.45f), palette::WithAlpha(BLACK, 0.0f));
    DrawRectangleGradientV(0, screenH - 32, screenW, 32, palette::WithAlpha(BLACK, 0.0f), palette::WithAlpha(BLACK, 0.45f));
    
    DrawRectangleGradientH(0, 0, 40, screenH, palette::WithAlpha(BLACK, 0.4f), palette::WithAlpha(BLACK, 0.0f));
    DrawRectangleGradientH(screenW - 40, 0, 40, screenH, palette::WithAlpha(BLACK, 0.0f), palette::WithAlpha(BLACK, 0.4f));

    // 7. TERMINAL BURN-IN (Subtle static metadata ghosts)
    const float burn = 0.01f + 0.005f * std::sin(time * 0.05f);
    DrawRectangle(20, 20, 30, 8, palette::WithAlpha(palette::ArchiveMuted, burn));
    DrawRectangle(screenW - 50, screenH - 28, 30, 8, palette::WithAlpha(palette::ArchiveMuted, burn));
}
