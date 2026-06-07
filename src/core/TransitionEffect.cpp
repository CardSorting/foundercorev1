#include "core/TransitionEffect.hpp"
#include "core/Layout.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include "core/Motion.hpp"
#include <cmath>

TransitionKind transition::kindForExit(int sceneIndex) {
    switch (sceneIndex) {
        case 0: return TransitionKind::RewindSmash;
        case 1: return TransitionKind::TimelineWhip;
        case 2: return TransitionKind::NodeZoom;
        case 3: return TransitionKind::TerminalBoot;
        case 4: return TransitionKind::DataWipe;
        case 5: return TransitionKind::AlertInterrupt;
        case 6: return TransitionKind::NodeZoom;
        case 7: return TransitionKind::AlertInterrupt;
        case 8: return TransitionKind::TimelineWhip;
        default: return TransitionKind::Crossfade;
    }
}

void transition::drawOverlay(TransitionKind kind, float t, float alpha) {
    if (alpha <= 0.01f) return;
    const int W = px::VW;
    const int H = px::VH;

    switch (kind) {
        case TransitionKind::RewindSmash: {
            // Timeline violently scrubs 2022 → 2015
            const float scrub = motion::easeInOutCubic(t);
            const int barY = layout::TIMELINE_Y();
            DrawText("2022", W - 40, barY - 20, 6, palette::WithAlpha(palette::AlertRed, alpha));
            const int cx = static_cast<int>(motion::lerp(W - 30.0f, 30.0f, scrub));
            DrawRectangle(cx - 2, barY - 14, 4, 28, palette::WithAlpha(palette::CapitalGold, alpha));
            DrawText("2015", 10, barY - 20, 6, palette::WithAlpha(palette::ResearchBlue, alpha * scrub));
            DrawRectangle(0, 0, W, H, palette::WithAlpha(BLACK, alpha * scrub * 0.5f));
            break;
        }
        case TransitionKind::TimelineWhip: {
            const float whip = motion::easeOutCubic(t);
            const int offset = static_cast<int>(whip * W);
            DrawRectangle(0, layout::TIMELINE_Y() - 2, W, 4,
                          palette::WithAlpha(palette::CapitalGold, alpha * 0.8f));
            DrawLine(offset, 0, offset - 40, H, palette::WithAlpha(WHITE, alpha * 0.3f));
            break;
        }
        case TransitionKind::DataWipe: {
            const float wipeX = t * (W + 40) - 20;
            for (int y = 0; y < H; y += 8) {
                DrawRectangle(static_cast<int>(wipeX), y, 12, 3,
                              palette::WithAlpha(palette::TerminalGreen, alpha * 0.6f));
            }
            DrawRectangle(static_cast<int>(wipeX), 0, W, H,
                          palette::WithAlpha(palette::ArchiveDark, alpha * t * 0.7f));
            break;
        }
        case TransitionKind::NodeZoom: {
            const float z = motion::easeInOutCubic(t);
            const int r = static_cast<int>(motion::lerp(20.0f, 200.0f, z));
            DrawCircleLines(layout::CX(), layout::FOCAL_Y(), r,
                            palette::WithAlpha(palette::ResearchBlue, alpha * (1.0f - z * 0.5f)));
            DrawRectangle(0, 0, W, H, palette::WithAlpha(BLACK, alpha * z * 0.4f));
            break;
        }
        case TransitionKind::AlertInterrupt: {
            const float flash = motion::pulse(t * 8.0f, 1.0f);
            DrawRectangle(0, layout::HEADER_Y(), W, 24,
                          palette::WithAlpha(palette::AlertRed, alpha * flash * 0.7f));
            DrawText("!! ALERT !!", layout::CX() - 28, layout::HEADER_Y() + 6, 6,
                     palette::WithAlpha(WHITE, alpha));
            break;
        }
        case TransitionKind::TerminalBoot: {
            const int lines = static_cast<int>(t * 8);
            for (int i = 0; i < lines && i < 6; ++i) {
                DrawText("LOADING...", 12, 60 + i * 8, 5,
                         palette::WithAlpha(palette::TerminalGreen, alpha * (i + 1) / 6.0f));
            }
            break;
        }
        case TransitionKind::Crossfade:
        default:
            DrawRectangle(0, 0, W, H, palette::WithAlpha(BLACK, alpha * 0.35f));
            break;
    }
}
