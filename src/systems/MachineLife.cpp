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
    const int drift = px::snap(motion::loop(time * 0.08f, 1.0f) * layout::CENTER_H());
    for (int y = layout::CENTER_Y(); y < layout::SAFE_Y(); y += 2) {
        const int mod = (y + drift) % 12;
        if (mod == 0) {
            DrawLine(24, y, px::VW - 24, y,
                     palette::WithAlpha(palette::ArchiveMuted, 0.08f * alpha));
        }
    }
    // Institutional Scanning beam
    const int beam = layout::CENTER_Y() + px::snap(motion::loop(time * 0.05f, 1.0f) * layout::CENTER_H());
    DrawRectangle(0, beam, px::VW, 2, palette::WithAlpha(palette::ArchiveText, 0.06f * alpha));
}

void drawMarginPackets(float time, float alpha) {
    for (int side = 0; side < 2; ++side) {
        const int baseX = side ? px::VW - 16 : 8;
        for (int i = 0; i < 8; ++i) {
            const float t = motion::loop(time * (0.2f + i * 0.04f) + i * 0.18f, 1.0f);
            const int y = layout::CENTER_TOP() + 12 + px::snap(t * (layout::CENTER_H() - 32));
            const int len = 3 + (i % 4);
            DrawRectangle(baseX, y, 1, len,
                          palette::WithAlpha(side ? palette::InfrastructureGreen : palette::ResearchBlue,
                                             0.3f * alpha));
            // Micro-telemetry bits
            if (i % 2 == 0) {
                DrawRectangle(baseX + (side ? -4 : 3), y + len / 2, 2, 1,
                              palette::WithAlpha(palette::ArchiveMuted, 0.18f * alpha));
            }
        }
    }
}

void drawInfrastructureBreath(float time, float alpha) {
    const float breath = motion::breathe(time, 0.3f);
    
    // Central machine core breathing
    DrawRectangle(layout::CX() - 60, layout::CENTER_BOTTOM() - 4, 120, 2,
                  palette::WithAlpha(palette::ArchiveGrid, 0.2f * breath * alpha));
    
    for (int i = 0; i < 6; ++i) {
        const float led = motion::pulse(time + i * 0.7f, 0.6f);
        DrawRectangle(12 + i * 45, layout::CENTER_TOP() + 6, 4, 4,
                      palette::WithAlpha(palette::TerminalGreen, led * 0.25f * alpha));
    }
}

void drawContextDiagnostics(float time, bool paused, Color accent, float alpha) {
    const float detail = paused ? 1.0f : 0.35f;
    const int y0 = layout::CONTEXT_Y() + 8;

    for (int i = 0; i < (paused ? 12 : 4); ++i) {
        const float blink = motion::pulse(time + i * 0.47f, 1.6f);
        const int x = 12 + (i * 37) % (px::VW - 48);
        const int y = y0 + (i % 3) * 28;
        tinyHex(x, y, static_cast<unsigned>(time * 120.0f) + i * 23u, accent,
                alpha * detail * (0.4f + blink * 0.4f));
    }

    if (paused) {
        // Institutional System Status
        char ts[32];
        std::snprintf(ts, sizeof(ts), "REPLAY_SIG_0x%05d", static_cast<int>(time * 60.0f) % 99999);
        DrawText(ts, 180, y0 + 58, 4, palette::WithAlpha(accent, 0.85f * alpha));

        for (int i = 0; i < 6; ++i) {
            const int gx = 12 + i * 42;
            const float graphPulse = motion::pulse(time + i * 0.2f, 1.0f);
            const int gh = 3 + px::snap(graphPulse * 8.0f);
            DrawRectangle(gx, layout::CONTEXT_Y() + 64 - gh, 32, gh,
                          palette::WithAlpha(accent, 0.15f * alpha));
            DrawRectangleLines(gx, layout::CONTEXT_Y() + 56, 32, 10,
                               palette::WithAlpha(palette::ArchiveMuted, 0.25f * alpha));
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
        const int y = layout::CENTER_Y() + 8 + (i * 31) % (layout::CENTER_H() - 16);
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
        const int py = layout::CENTER_Y() + px::snap(packetT * layout::CENTER_H());
        rect(layout::CX() - 20, py, 40, 1, palette::WithAlpha(palette::ArchiveGrid, 0.15f * alpha));
    }
}

} // namespace life
