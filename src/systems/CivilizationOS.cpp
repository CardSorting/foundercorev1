#include "systems/CivilizationOS.hpp"
#include "systems/MachineLife.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace civ {
namespace {

void textCentered(const char* text, int y, int size, Color color) {
    if (!text) return;
    const int w = MeasureText(text, size);
    DrawText(text, layout::CX - w / 2, y, size, color);
}

void tinyText(const char* text, int x, int y, Color color) {
    if (!text) return;
    DrawText(text, x, y, 4, color);
}

void bar(int x, int y, int w, float value, Color color, float alpha) {
    const int fill = px::snap(std::clamp(value, 0.0f, 1.0f) * w);
    DrawRectangle(x, y, w, 4, palette::WithAlpha(palette::ArchiveMuted, 0.18f * alpha));
    DrawRectangle(x, y, fill, 4, palette::WithAlpha(color, 0.82f * alpha));
    DrawRectangleLines(x, y, w, 4, palette::WithAlpha(palette::ArchiveMuted, 0.32f * alpha));
}

void ditherBand(int x, int y, int w, int h, Color color, int phase, float alpha) {
    for (int yy = 0; yy < h; yy += 2) {
        const int start = ((yy + phase) % 4 == 0) ? 0 : 2;
        for (int xx = start; xx < w; xx += 4) {
            DrawRectangle(x + xx, y + yy, 1, 1, palette::WithAlpha(color, 0.22f * alpha));
        }
    }
}

void microGraph(int x, int y, int w, Color accent, float sceneTime, float alpha) {
    DrawRectangle(x, y, w, 14, palette::WithAlpha(palette::ArchiveDark, 0.62f * alpha));
    for (int i = 0; i < w; i += 3) {
        const float v = motion::pulse(sceneTime * 0.35f + i * 0.12f, 0.85f);
        const int h = 2 + px::snap(v * 9.0f);
        DrawRectangle(x + i, y + 12 - h, 2, h,
                      palette::WithAlpha(accent, (0.25f + v * 0.35f) * alpha));
    }
    DrawRectangleLines(x, y, w, 14, palette::WithAlpha(palette::ArchiveMuted, 0.22f * alpha));
}

void drawZoneRails(float alpha) {
    DrawRectangle(0, layout::CENTER_Y - 1, px::VW, 1,
                  palette::WithAlpha(palette::ArchiveMuted, 0.18f * alpha));
    DrawRectangle(0, layout::CONTEXT_Y - 1, px::VW, 1,
                  palette::WithAlpha(palette::ArchiveMuted, 0.26f * alpha));
    DrawRectangle(0, layout::SAFE_Y, px::VW, 1,
                  palette::WithAlpha(palette::ArchiveMuted, 0.18f * alpha));
    DrawRectangle(0, layout::SAFE_Y + 1, px::VW, layout::SAFE_H - 1,
                  palette::WithAlpha(BLACK, 0.22f * alpha));
}

void drawPayoffMeter(float sceneTime, int density, Color accent, float alpha) {
    const int ticks = 7;
    const int x = px::VW - 11;
    const int y0 = layout::CENTER_Y + 22;
    const float beat = payoffPulse(sceneTime);
    for (int i = 0; i < ticks; ++i) {
        const float phase = motion::loop(sceneTime / 1.25f + i * 0.19f, 1.0f);
        const int h = 7 + (i % 3) * 3;
        const float hot = phase < 0.12f ? 1.0f - phase / 0.12f : 0.0f;
        DrawRectangle(x, y0 + i * 31, 3, h,
                      palette::WithAlpha(i < density + 2 ? accent : palette::ArchiveMuted,
                                         alpha * (0.25f + hot * 0.75f + beat * 0.25f)));
    }
}

void drawFooterSystem(const EditorialCue& cue, const StoryState& story,
                      float sceneTime, float alpha) {
    DrawRectangle(0, layout::CONTEXT_Y, px::VW, layout::CONTEXT_H,
                  palette::WithAlpha(palette::ArchiveGraphite, 0.88f * alpha));
    DrawRectangle(0, layout::CONTEXT_Y, px::VW, 1,
                  palette::WithAlpha(palette::ArchiveText, 0.12f * alpha));
    
    // Bottom accent bar
    DrawRectangle(0, px::VH - 4, px::VW, 4, palette::WithAlpha(cue.accent, 0.25f * alpha));

    char sceneBuf[24];
    std::snprintf(sceneBuf, sizeof(sceneBuf), "ARCADE_SYS_%02d", cue.sceneNumber);
    drawMicroLedger(12, layout::CONTEXT_Y + 12, "TERMINAL", sceneBuf, cue.accent, alpha);

    drawMicroLedger(12, layout::CONTEXT_Y + 28, "OPERATOR",
                    story.activeInstitution ? story.activeInstitution : "ROOT", cue.accent, alpha);
    drawMicroLedger(112, layout::CONTEXT_Y + 12, "REGIME",
                    story.activeConcept ? story.activeConcept : "HISTORY", cue.accent, alpha);
    drawMicroLedger(112, layout::CONTEXT_Y + 28, "CHRONO",
                    cue.year ? cue.year : "----", cue.accent, alpha);

    // Active diagnostic pulses
    for (int i = 0; i < 3; i++) {
        const float ledPulse = motion::pulse(sceneTime + i, 2.0f);
        DrawRectangle(px::VW - 45 + i * 12, layout::CONTEXT_Y + 12, 8, 4, palette::WithAlpha(cue.accent, alpha * (0.2f + ledPulse * 0.6f)));
    }

    tinyText(cue.footerLeft ? cue.footerLeft : "EDITORIAL CORE SYNCED",
             12, layout::CONTEXT_Y + 46, palette::WithAlpha(palette::ArchiveMuted, 0.95f * alpha));
    tinyText(cue.footerRight ? cue.footerRight : "PIXEL_PASS_ACTIVE",
             142, layout::CONTEXT_Y + 46, palette::WithAlpha(palette::ArchiveMuted, 0.95f * alpha));

    char clockBuf[24];
    std::snprintf(clockBuf, sizeof(clockBuf), "FRAME_%06d", static_cast<int>(sceneTime * 60.0f));
    tinyText(clockBuf, 212, layout::CONTEXT_Y + 46,
             palette::WithAlpha(cue.accent, 0.78f * alpha));
    
    microGraph(212, layout::CONTEXT_Y + 12, 42, cue.accent, sceneTime, alpha);

    // Power/System levels
    bar(12, layout::CONTEXT_Y + 58, 46, story.tensionLevel, palette::AlertRed, alpha);
    bar(70, layout::CONTEXT_Y + 58, 46, story.adoptionLevel, palette::ArchiveText, alpha);
    bar(128, layout::CONTEXT_Y + 58, 46, story.capitalIntensity, palette::CapitalGold, alpha);
    bar(186, layout::CONTEXT_Y + 58, 46, story.computeIntensity, palette::ComputeGreen, alpha);
    
    tinyText("TEN", 12, layout::CONTEXT_Y + 65, palette::WithAlpha(palette::ArchiveMuted, 0.65f * alpha));
    tinyText("ADP", 70, layout::CONTEXT_Y + 65, palette::WithAlpha(palette::ArchiveMuted, 0.65f * alpha));
    tinyText("CAP", 128, layout::CONTEXT_Y + 65, palette::WithAlpha(palette::ArchiveMuted, 0.65f * alpha));
    tinyText("GPU", 186, layout::CONTEXT_Y + 65, palette::WithAlpha(palette::ArchiveMuted, 0.65f * alpha));

    const int scanX = 12 + px::snap(motion::loop(sceneTime * 0.12f, 1.0f) * 220.0f);
    DrawRectangle(scanX, layout::CONTEXT_Y + 2, 1, 62,
                  palette::WithAlpha(cue.accent, 0.22f * alpha));
}

void drawEditorialStrike(const EditorialCue& cue, float sceneTime, float alpha) {
    DrawRectangle(0, layout::TOP_Y, px::VW, layout::TOP_H,
                  palette::WithAlpha(palette::ArchiveDark, 0.78f * alpha));
    DrawRectangle(0, 0, 5, layout::TOP_H, palette::WithAlpha(cue.accent, 0.9f * alpha));

    if (cue.year) {
        DrawText(cue.year, 13, layout::HEADER_Y, 9,
                 palette::WithAlpha(cue.accent, alpha));
    }

    const int headlineSize = cue.headline && std::strlen(cue.headline) > 20 ? 8 : 10;
    textCentered(cue.headline, layout::HEADER_Y + 16, headlineSize,
                 palette::WithAlpha(palette::ArchiveText, alpha));
    textCentered(cue.emotion, layout::CAPTION_Y, 5,
                 palette::WithAlpha(palette::ArchiveMuted, 0.95f * alpha));

    const float strike = payoffPulse(sceneTime, 1.25f);
    DrawRectangle(0, layout::TOP_H - 3, px::snap(px::VW * strike), 2,
                  palette::WithAlpha(cue.accent, 0.82f * alpha));
}

} // namespace

float payoffPulse(float sceneTime, float interval) {
    const float phase = motion::loop(sceneTime, interval);
    return phase < 0.16f ? 1.0f - phase / 0.16f : 0.0f;
}

float impactAfter(float sceneTime, float trigger, float duration) {
    return 1.0f - motion::smoothstep(trigger, trigger + duration, sceneTime);
}

void drawBackdrop(float sceneTime, float alpha, int density, Color accent) {
    DrawRectangle(0, 0, px::VW, px::VH, palette::WithAlpha(palette::ArchiveDark, alpha));

    const int step = std::max(8, 20 - density * 3);
    const int drift = px::snap(motion::loop(sceneTime * 0.018f, 1.0f) * step);
    for (int x = -step + drift; x < px::VW; x += step) {
        DrawLine(x, layout::CENTER_Y, x, layout::SAFE_Y,
                 palette::WithAlpha(palette::ArchiveGrid, (0.35f + density * 0.06f) * alpha));
    }
    for (int y = layout::CENTER_Y; y < layout::SAFE_Y; y += step) {
        DrawLine(0, y, px::VW, y,
                 palette::WithAlpha(palette::ArchiveGrid, (0.26f + density * 0.04f) * alpha));
    }

    for (int y = layout::CENTER_Y + 4; y < layout::SAFE_Y; y += 9) {
        DrawLine(0, y, px::VW, y, palette::WithAlpha(BLACK, 0.08f * alpha));
    }

    ditherBand(0, layout::CENTER_Y, 38, layout::CENTER_H,
               palette::ArchiveMuted, px::snap(sceneTime * 6.0f), alpha * 0.34f);
    ditherBand(px::VW - 38, layout::CENTER_Y, 38, layout::CENTER_H,
               palette::ArchiveMuted, px::snap(sceneTime * 6.0f) + 2, alpha * 0.28f);
    DrawRectangle(0, layout::CENTER_Y, 10, layout::CENTER_H,
                  palette::WithAlpha(BLACK, 0.18f * alpha));
    DrawRectangle(px::VW - 10, layout::CENTER_Y, 10, layout::CENTER_H,
                  palette::WithAlpha(BLACK, 0.18f * alpha));

    const int microRows = 7 + density * 2;
    for (int i = 0; i < microRows; ++i) {
        const int x = 8 + (i * 37) % (px::VW - 28);
        const int y = layout::CENTER_Y + 8 + (i * 29) % (layout::CENTER_H - 28);
        const float blink = motion::pulse(sceneTime + i * 0.41f, 0.75f);
        DrawRectangle(x, y, 8 + (i % 4) * 5, 1,
                      palette::WithAlpha(palette::ArchiveMuted, alpha * (0.06f + blink * 0.08f)));
    }

    for (int i = 0; i < density; ++i) {
        const int x = 14 + i * 23;
        microGraph(x, layout::CENTER_BOTTOM - 18 - (i % 2) * 11, 20,
                   i % 2 ? palette::ArchiveMuted : palette::ResearchBlue,
                   sceneTime + i, alpha * 0.35f);
    }

    life::drawAmbient(life::ambientTime(), alpha, density);
    life::drawPremonition(life::ambientTime(), alpha, accent);
    drawZoneRails(alpha);
}

void drawEditorialFrame(const EditorialCue& cue, const StoryState& story,
                        float sceneTime, float alpha) {
    drawEditorialStrike(cue, sceneTime, alpha);
    drawPayoffMeter(sceneTime, cue.density, cue.accent, alpha);
    drawFooterSystem(cue, story, sceneTime, alpha);
    life::drawContextDiagnostics(life::ambientTime(), life::microDetailActive(),
                                 cue.accent, alpha);
    if (life::microDetailActive()) {
        DrawText("PAUSED // MICRO DETAIL ACTIVE", 12, layout::TOP_H + 2, 4,
                 palette::WithAlpha(cue.accent, 0.55f * alpha));
    }
}

void drawCenterReticle(float sceneTime, Color accent, float alpha) {
    const int pulse = px::snap(payoffPulse(sceneTime, 1.25f) * 6.0f);
    const int x = layout::CX;
    const int y = layout::FOCAL_Y;

    // Sacred Pillar - Vertical Gravity
    DrawRectangle(x - 1, layout::CENTER_TOP, 2, layout::CENTER_H, palette::WithAlpha(accent, 0.12f * alpha));
    
    // Horizontal Crosshairs
    DrawRectangle(layout::CENTER_BAND_L, y, 40 + pulse, 1,
                  palette::WithAlpha(accent, 0.28f * alpha));
    DrawRectangle(layout::CENTER_BAND_R - 40 - pulse, y, 40 + pulse, 1,
                  palette::WithAlpha(accent, 0.28f * alpha));

    // Vertical Accents
    DrawRectangle(x, layout::CENTER_TOP, 1, 32 + pulse,
                  palette::WithAlpha(accent, 0.24f * alpha));
    DrawRectangle(x, layout::CENTER_BOTTOM - 32 - pulse, 1, 32 + pulse,
                  palette::WithAlpha(accent, 0.24f * alpha));

    // Gravitational Core
    DrawCircleLines(x, y, 12 + pulse / 2, palette::WithAlpha(accent, 0.35f * alpha));
    if (pulse > 4) {
        DrawCircle(x, y, 2, palette::WithAlpha(palette::SignalWhite, alpha));
    }
}

void drawSignalRain(int x, int y, int w, int h, int count, Color color,
                    float sceneTime, float alpha) {
    for (int i = 0; i < count; ++i) {
        const int pxX = x + (i * 23) % std::max(1, w);
        const int pxY = y + px::snap(motion::loop(sceneTime * (0.22f + i * 0.01f) + i * 0.17f, 1.0f) * h);
        const int len = 3 + (i % 5);
        DrawRectangle(pxX, pxY, 1, len, palette::WithAlpha(color, 0.18f * alpha));
    }
}

void drawMicroLedger(int x, int y, const char* label, const char* value,
                     Color accent, float alpha) {
    tinyText(label, x, y, palette::WithAlpha(accent, 0.82f * alpha));
    tinyText(value, x, y + 6, palette::WithAlpha(palette::ArchiveText, 0.9f * alpha));
}

void drawAdoptionCounter(int x, int y, int w, float level, Color accent,
                         float sceneTime, float alpha) {
    const int blocks = 12;
    const int active = px::snap(std::clamp(level, 0.0f, 1.0f) * blocks);
    for (int i = 0; i < blocks; ++i) {
        const float blink = i == active ? motion::pulse(sceneTime, 2.2f) : 0.0f;
        DrawRectangle(x + i * (w / blocks), y, std::max(2, w / blocks - 2), 6,
                      palette::WithAlpha(i <= active ? accent : palette::ArchiveMuted,
                                         alpha * (i <= active ? 0.65f + blink * 0.25f : 0.16f)));
    }
}

void drawImpactFlash(float sceneTime, float trigger, Color color, float alpha) {
    const float flash = impactAfter(sceneTime, trigger, 0.22f);
    if (flash <= 0.01f || sceneTime < trigger) return;
    DrawRectangle(0, 0, px::VW, px::VH, palette::WithAlpha(color, alpha * flash * 0.16f));
    DrawRectangle(2, layout::CENTER_Y + 2, px::VW - 4, layout::CENTER_H - 4,
                  palette::WithAlpha(WHITE, alpha * flash * 0.04f));
}

void drawRewindSpine(float sceneTime, float alpha) {
    const int x = layout::CX;
    const int top = layout::CENTER_Y + 12;
    const int bottom = layout::CENTER_BOTTOM - 14;
    const int cursor = px::snap(motion::lerp(static_cast<float>(bottom), static_cast<float>(top),
                                            motion::easeInOutCubic(motion::clamp01(sceneTime / 2.2f))));
    DrawRectangle(x - 1, top, 2, bottom - top, palette::WithAlpha(palette::ArchiveMuted, 0.45f * alpha));
    const int years[] = {2022, 2020, 2019, 2018, 2016, 2015};
    for (int i = 0; i < 6; ++i) {
        const int y = top + i * ((bottom - top) / 5);
        char buf[8];
        std::snprintf(buf, sizeof(buf), "%d", years[i]);
        const bool active = std::abs(cursor - y) < 16;
        DrawRectangle(x - 26, y, 52, 1,
                      palette::WithAlpha(active ? palette::CapitalGold : palette::ArchiveMuted,
                                         (active ? 0.85f : 0.28f) * alpha));
        textCentered(buf, y - 8, active ? 7 : 5,
                     palette::WithAlpha(active ? palette::ArchiveText : palette::ArchiveMuted, alpha));
    }
    DrawRectangle(x - 46, cursor - 3, 92, 6, palette::WithAlpha(palette::CapitalGold, 0.75f * alpha));
    DrawRectangle(0, cursor, px::VW, 1, palette::WithAlpha(WHITE, 0.25f * alpha));
}

} // namespace civ
