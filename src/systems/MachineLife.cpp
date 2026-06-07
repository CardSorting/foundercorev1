#include "systems/MachineLife.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"

#include <cstdio>

namespace life {
namespace {

float gAmbient = 0.0f;
bool gMicroDetail = false;

void tinyHex(int x, int y, unsigned seed, Color accent, float alpha) {
    char buf[8];
    std::snprintf(buf, sizeof(buf), "%04X", (seed * 7919u + 104729u) & 0xFFFFu);
    DrawText(buf, x, y, 4, palette::WithAlpha(accent, alpha));
}

static void rect(int x, int y, int w, int h, Color c) {
    DrawRectangle(x, y, w, h, c);
}

} // namespace

void tick(float dt) { gAmbient += dt; }
float ambientTime() { return gAmbient; }
void setMicroDetailActive(bool active) { gMicroDetail = active; }
bool microDetailActive() { return gMicroDetail; }

void drawScanlineDrift(float time, float alpha) {
    const int drift = px::snap(motion::loop(time * 0.11f, 1.0f) * layout::CENTER_H);
    for (int y = layout::CENTER_Y; y < layout::SAFE_Y; y += 3) {
        const int mod = (y + drift) % 9;
        if (mod == 0) {
            DrawLine(12, y, px::VW - 12, y,
                     palette::WithAlpha(palette::ArchiveMuted, 0.05f * alpha));
        }
    }
    const int beam = layout::CENTER_Y + px::snap(motion::loop(time * 0.07f, 1.0f) * layout::CENTER_H);
    DrawRectangle(0, beam, px::VW, 1, palette::WithAlpha(palette::ArchiveText, 0.04f * alpha));
}

void drawMarginPackets(float time, float alpha) {
    for (int side = 0; side < 2; ++side) {
        const int baseX = side ? px::VW - 14 : 6;
        for (int i = 0; i < 6; ++i) {
            const float t = motion::loop(time * (0.18f + i * 0.03f) + i * 0.21f, 1.0f);
            const int y = layout::CENTER_Y + 8 + px::snap(t * (layout::CENTER_H - 24));
            const int len = 2 + (i % 3);
            DrawRectangle(baseX, y, 1, len,
                          palette::WithAlpha(side ? palette::ComputeGreen : palette::ResearchBlue,
                                             0.22f * alpha));
            if (i % 2 == 0) {
                DrawRectangle(baseX + (side ? -3 : 2), y + len, 2, 1,
                              palette::WithAlpha(palette::ArchiveMuted, 0.14f * alpha));
            }
        }
    }
}

void drawInfrastructureBreath(float time, float alpha) {
    const float breath = motion::breathe(time, 0.35f);
    DrawRectangle(layout::CENTER_BAND_L, layout::CENTER_BOTTOM - 2,
                  layout::CENTER_BAND_R - layout::CENTER_BAND_L, 1,
                  palette::WithAlpha(palette::ArchiveGrid, 0.12f * breath * alpha));
    for (int i = 0; i < 4; ++i) {
        const float led = motion::pulse(time + i * 0.9f, 0.55f);
        DrawRectangle(16 + i * 58, layout::CENTER_Y + 4, 3, 3,
                      palette::WithAlpha(palette::TerminalGreen, led * 0.18f * alpha));
    }
}

void drawContextDiagnostics(float time, bool paused, Color accent, float alpha) {
    const float detail = paused ? 1.0f : 0.28f;
    const int y0 = layout::CONTEXT_Y + 6;

    for (int i = 0; i < (paused ? 8 : 3); ++i) {
        const float blink = motion::pulse(time + i * 0.53f, 1.4f);
        const int x = 8 + (i * 31) % (px::VW - 40);
        const int y = y0 + (i % 2) * 34;
        tinyHex(x, y, static_cast<unsigned>(time * 100.0f) + i * 17u, accent,
                alpha * detail * (0.35f + blink * 0.35f));
    }

    if (paused) {
        char ts[16];
        std::snprintf(ts, sizeof(ts), "SYS:%05d", static_cast<int>(time * 60.0f) % 100000);
        DrawText(ts, 200, y0 + 52, 4, palette::WithAlpha(accent, 0.72f * alpha));

        for (int i = 0; i < 5; ++i) {
            const int gx = 14 + i * 48;
            const int gh = 2 + px::snap(motion::pulse(time + i, 0.8f) * 6.0f);
            DrawRectangle(gx, layout::CONTEXT_Y + 58 - gh, 36, gh,
                          palette::WithAlpha(accent, 0.12f * alpha));
            DrawRectangleLines(gx, layout::CONTEXT_Y + 52, 36, 8,
                               palette::WithAlpha(palette::ArchiveMuted, 0.2f * alpha));
        }
    }
}

void drawPremonition(float time, float alpha, Color color) {
    // TIER 4 — PREMONITION: Future pressure entering frame early.
    // Subtle pulses or ghosts in the margins
    const float pulse = motion::pulse(time * 0.5f, 3.0f);
    if (pulse > 0.6f) {
        const float a = (pulse - 0.6f) / 0.4f * 0.08f * alpha;
        DrawRectangle(0, 0, px::VW, px::VH, palette::WithAlpha(color, a));
        // Ghostly institutional silhouettes in corners
        for (int i = 0; i < 4; i++) {
            const int cornerX = (i % 2) ? px::VW - 40 : 0;
            const int cornerY = (i / 2) ? px::VH - 40 : 0;
            rect(cornerX, cornerY, 40, 40, palette::WithAlpha(color, a * 0.5f));
        }
    }
}

void drawAmbient(float time, float alpha, int density) {
    drawScanlineDrift(time, alpha);
    drawMarginPackets(time, alpha * (0.5f + density * 0.08f));
    drawInfrastructureBreath(time, alpha);

    // TIER 3 — MACHINE LIFE: Tiny environmental intelligence.
    const int ledRows = 5 + density * 2;
    for (int i = 0; i < ledRows; ++i) {
        const int x = 12 + (i * 41) % (px::VW - 24);
        const int y = layout::CENTER_Y + 8 + (i * 31) % (layout::CENTER_H - 16);
        const float blink = motion::pulse(time + i * 0.45f, 2.0f);
        
        // Metadata cycling
        if (i % 3 == 0 && blink > 0.7f) {
            tinyHex(x, y, static_cast<unsigned>(time * 10.0f) + i, palette::ArchiveMuted, alpha * 0.25f);
        } else {
            // Blinking LEDs
            rect(x, y, 2, 2, palette::WithAlpha(palette::ArchiveText, alpha * (0.05f + blink * 0.15f)));
        }
    }

    // Packet flicker in central band
    for (int i = 0; i < 4; i++) {
        const float packetT = motion::loop(time * 0.8f + i * 0.25f, 1.0f);
        const int py = layout::CENTER_Y + px::snap(packetT * layout::CENTER_H);
        rect(layout::CX - 20, py, 40, 1, palette::WithAlpha(palette::ArchiveGrid, 0.15f * alpha));
    }
}

} // namespace life
