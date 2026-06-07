#include "systems/CivilizationOS.hpp"
#include "systems/MachineLife.hpp"
#include "systems/PrimitiveIcon.hpp"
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
    DrawText(text, layout::CX() - w / 2, y, size, color);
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
    DrawRectangle(0, layout::CENTER_Y() - 1, px::VW, 1,
                  palette::WithAlpha(palette::ArchiveMuted, 0.18f * alpha));
    DrawRectangle(0, layout::CONTEXT_Y() - 1, px::VW, 1,
                  palette::WithAlpha(palette::ArchiveMuted, 0.26f * alpha));
    DrawRectangle(0, layout::SAFE_Y(), px::VW, 1,
                  palette::WithAlpha(palette::ArchiveMuted, 0.18f * alpha));
    DrawRectangle(0, layout::SAFE_Y() + 1, px::VW, layout::SAFE_H() - 1,
                  palette::WithAlpha(BLACK, 0.22f * alpha));
}

void drawPayoffMeter(float sceneTime, int density, Color accent, float alpha) {
    const int ticks = 7;
    const int x = px::VW - 11;
    const int y0 = layout::CENTER_Y() + 22;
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
    // Vertical Monumentalism - The Context Slab
    DrawRectangle(0, layout::CONTEXT_Y(), px::VW, layout::CONTEXT_H(),
                  palette::WithAlpha(palette::ArchiveDark, 0.95f * alpha));
    DrawRectangle(0, layout::CONTEXT_Y(), px::VW, 2,
                  palette::WithAlpha(palette::ArchiveText, 0.2f * alpha));
    
    // Industrial Accent Bar
    DrawRectangle(0, px::VH - 6, px::VW, 6, palette::WithAlpha(cue.accent, 0.35f * alpha));

    char sceneBuf[32];
    std::snprintf(sceneBuf, sizeof(sceneBuf), "HISTORICAL_RECORD_%02d", cue.sceneNumber);
    drawMicroLedger(12, layout::CONTEXT_Y() + 12, "ARCHIVE_SYS", sceneBuf, cue.accent, alpha);

    drawMicroLedger(12, layout::CONTEXT_Y() + 32, "INSTITUTION",
                    story.activeInstitution ? story.activeInstitution : "ROOT_OS", cue.accent, alpha);
    drawMicroLedger(124, layout::CONTEXT_Y() + 12, "STRATEGIC_ERA",
                    story.activeConcept ? story.activeConcept : "CIVILIZATION", cue.accent, alpha);
    drawMicroLedger(124, layout::CONTEXT_Y() + 32, "CHRONOLOGY",
                    cue.year ? cue.year : "PRE_ERA", cue.accent, alpha);

    // Active Systems Heartbeat
    for (int i = 0; i < 4; i++) {
        const float ledPulse = motion::pulse(sceneTime * 1.2f + i * 0.4f, 2.0f);
        DrawRectangle(px::VW - 60 + i * 14, layout::CONTEXT_Y() + 12, 10, 5, palette::WithAlpha(cue.accent, alpha * (0.3f + ledPulse * 0.7f)));
    }

    char clockBuf[32];
    std::snprintf(clockBuf, sizeof(clockBuf), "TL_SIG_0x%06X", static_cast<int>(sceneTime * 1000.0f) % 0xFFFFFF);
    tinyText(clockBuf, 206, layout::CONTEXT_Y() + 32, palette::WithAlpha(cue.accent, 0.85f * alpha));
    
    microGraph(206, layout::CONTEXT_Y() + 44, 46, cue.accent, sceneTime, alpha);

    // Civilization-Scale Metrics
    const int barY = layout::CONTEXT_Y() + 68;
    bar(12, barY, 52, story.tensionLevel, palette::AlertRed, alpha);
    bar(74, barY, 52, story.adoptionLevel, palette::ArchiveText, alpha);
    bar(136, barY, 52, story.capitalIntensity, palette::CapitalGold, alpha);
    bar(198, barY, 52, story.computeIntensity, palette::ComputeGreen, alpha);
    
    tinyText("TNS", 12, barY + 6, palette::WithAlpha(palette::ArchiveMuted, 0.75f * alpha));
    tinyText("ADP", 74, barY + 6, palette::WithAlpha(palette::ArchiveMuted, 0.75f * alpha));
    tinyText("CAP", 136, barY + 6, palette::WithAlpha(palette::ArchiveMuted, 0.75f * alpha));
    tinyText("GPU", 198, barY + 6, palette::WithAlpha(palette::ArchiveMuted, 0.75f * alpha));

    // Scanning Instrument Line
    const int scanX = 12 + px::snap(motion::loop(sceneTime * 0.1f, 1.0f) * 236.0f);
    DrawRectangle(scanX, layout::CONTEXT_Y() + 4, 1, 74, palette::WithAlpha(cue.accent, 0.28f * alpha));
}

void drawEditorialStrike(const EditorialCue& cue, float sceneTime, float alpha) {
    // The Narrative Slab
    DrawRectangle(0, layout::TOP_Y(), px::VW, layout::TOP_H(),
                  palette::WithAlpha(palette::ArchiveDark, 0.9f * alpha));
    DrawRectangle(0, 0, 8, layout::TOP_H(), palette::WithAlpha(cue.accent, 0.95f * alpha));

    if (cue.year) {
        DrawText(cue.year, 16, layout::HEADER_Y() - 2, 10,
                 palette::WithAlpha(cue.accent, alpha));
    }

    const int headlineSize = cue.headline && std::strlen(cue.headline) > 18 ? 10 : 12;
    textCentered(cue.headline, layout::HEADER_Y() + 20, headlineSize,
                 palette::WithAlpha(palette::ArchiveText, alpha));
    textCentered(cue.emotion, layout::CAPTION_Y() + 4, 6,
                 palette::WithAlpha(palette::ArchiveMuted, 0.98f * alpha));

    const float strike = payoffPulse(sceneTime, 1.25f);
    DrawRectangle(0, layout::TOP_H() - 4, px::snap(px::VW * strike), 3,
                  palette::WithAlpha(cue.accent, 0.9f * alpha));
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

    // Vertical Monumentalism - Primary Architecture
    int step = std::max(12, 24 - density * 2);
    if (px::VW < 200) step *= 2;
    const int drift = px::snap(motion::loop(sceneTime * 0.012f, 1.0f) * step);
    
    // The Historical Grid
    for (int x = -step + drift; x < px::VW; x += step) {
        DrawLine(x, layout::CENTER_TOP(), x, layout::CENTER_BOTTOM(),
                 palette::WithAlpha(palette::ArchiveGrid, (0.25f + density * 0.05f) * alpha));
    }
    for (int y = layout::CENTER_TOP(); y < layout::CENTER_BOTTOM(); y += step) {
        DrawLine(0, y, px::VW, y,
                 palette::WithAlpha(palette::ArchiveGrid, (0.18f + density * 0.04f) * alpha));
    }

    // Central Nervous System Rails
    DrawRectangle(layout::CX() - 24, layout::CENTER_TOP(), 1, layout::CENTER_H(), palette::WithAlpha(palette::ArchiveGrid, 0.15f * alpha));
    DrawRectangle(layout::CX() + 24, layout::CENTER_TOP(), 1, layout::CENTER_H(), palette::WithAlpha(palette::ArchiveGrid, 0.15f * alpha));

    // Information Density - Tier 3 Micro-Machine Life
    ditherBand(0, layout::CENTER_Y(), 42, layout::CENTER_H(),
               palette::ArchiveMuted, px::snap(sceneTime * 8.0f), alpha * 0.38f);
    ditherBand(px::VW - 42, layout::CENTER_Y(), 42, layout::CENTER_H(),
               palette::ArchiveMuted, px::snap(sceneTime * 8.0f) + 2, alpha * 0.32f);

    const int microNodes = 8 + density * 3;
    for (int i = 0; i < microNodes; ++i) {
        const int x = 12 + (i * 43) % (px::VW - 24);
        const int y = layout::CENTER_TOP() + 12 + (i * 31) % (layout::CENTER_H() - 24);
        const float blink = motion::pulse(sceneTime + i * 0.35f, 0.8f);
        DrawRectangle(x, y, 6 + (i % 3) * 8, 1,
                      palette::WithAlpha(palette::ArchiveMuted, alpha * (0.05f + blink * 0.1f)));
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
        DrawText("PAUSED // MICRO DETAIL ACTIVE", 12, layout::TOP_H() + 2, 4,
                 palette::WithAlpha(cue.accent, 0.55f * alpha));
    }
}

void drawCenterReticle(float sceneTime, Color accent, float alpha) {
    const int pulse = px::snap(payoffPulse(sceneTime, 1.25f) * 8.0f);
    const int x = layout::CX();
    const int y = layout::FOCAL_Y();

    // The Sacred Pillar - History Gravity
    DrawRectangle(x - 2, layout::CENTER_TOP(), 4, layout::CENTER_H(), palette::WithAlpha(accent, 0.08f * alpha));
    DrawRectangle(x - 1, layout::CENTER_TOP(), 2, layout::CENTER_H(), palette::WithAlpha(palette::SignalWhite, 0.12f * alpha));
    
    // Strategic Crosshairs
    DrawRectangle(layout::CENTER_BAND_L(), y, 48 + pulse, 1, palette::WithAlpha(accent, 0.35f * alpha));
    DrawRectangle(layout::CENTER_BAND_R() - 48 - pulse, y, 48 + pulse, 1, palette::WithAlpha(accent, 0.35f * alpha));

    // Institutional Lock Accents
    DrawRectangle(x - 16, layout::CENTER_TOP(), 32, 2, palette::WithAlpha(accent, 0.4f * alpha));
    DrawRectangle(x - 16, layout::CENTER_BOTTOM() - 2, 32, 2, palette::WithAlpha(accent, 0.4f * alpha));

    // Gravitational Core Ignition
    DrawCircleLines(x, y, 16 + pulse / 2, palette::WithAlpha(accent, 0.45f * alpha));
    if (pulse > 5) {
        icon::drawPixelBloom({(float)x, (float)y}, 12, palette::SignalWhite, alpha);
    }
}

void drawSignalRain(int x, int y, int w, int h, int count, Color color,
                    float sceneTime, float alpha) {
    // LOD: Reduce density on small screens
    const int actualCount = (px::VW < 200) ? count / 3 : count;
    for (int i = 0; i < actualCount; ++i) {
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
    DrawRectangle(2, layout::CENTER_Y() + 2, px::VW - 4, layout::CENTER_H() - 4,
                  palette::WithAlpha(WHITE, alpha * flash * 0.04f));
}

void drawRewindSpine(float sceneTime, float alpha) {
    const int x = layout::CX();
    const int top = layout::CENTER_Y() + 12;
    const int bottom = layout::CENTER_BOTTOM() - 14;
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
