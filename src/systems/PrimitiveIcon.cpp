#include "systems/PrimitiveIcon.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include "core/Motion.hpp"
#include <cmath>
#include <cstring>

namespace icon {

static void rect(int x, int y, int w, int h, Color c) {
    DrawRectangle(x, y, w, h, c);
}

static void rectOutline(int x, int y, int w, int h, Color c) {
    DrawRectangleLines(x, y, w, h, c);
}

void drawGridBackground(float time, float alpha) {
    const int drift = px::snap(motion::loop(time * 0.02f, 1.0f) * 8.0f);
    for (int x = -8 + drift; x < px::VW; x += 16) {
        DrawLine(x, 0, x, px::VH, palette::WithAlpha(palette::ArchiveGrid, 0.6f * alpha));
    }
    for (int y = 0; y < px::VH; y += 16) {
        DrawLine(0, y, px::VW, y, palette::WithAlpha(palette::ArchiveGrid, 0.4f * alpha));
    }
}

void drawHorizonLine(int y, Color color, float alpha) {
    DrawLine(0, y, px::VW, y, palette::WithAlpha(color, alpha));
}

void drawMapContour(float time, float alpha) {
    // Abstract hierarchy-map blobs — low opacity and kept inside the vertical center band.
    const Vector2 blobs[] = {{112, 150}, {150, 176}, {124, 224}, {164, 262}, {138, 306}, {184, 338}};
    for (int i = 0; i < 6; ++i) {
        const float r = 18.0f + 3.0f * std::sin(time * 0.2f + i);
        DrawCircleV(blobs[i], r, palette::WithAlpha(palette::ArchiveGraphite, 0.35f * alpha));
    }
}

void drawInstitutionTower(Vector2 base, int width, int height, Color body, Color accent,
                          float time, float labPulse, float alpha) {
    const int x = px::snap(base.x - width / 2.0f);
    const int y = px::snap(base.y - height);
    const Color fill = palette::WithAlpha(body, 0.55f * alpha);
    const Color edge = palette::WithAlpha(accent, 0.9f * alpha);

    rect(x, y, width, height, fill);
    rectOutline(x, y, width, height, edge);

    // Lit windows — 2×3 grid
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 2; ++col) {
            const float blink = motion::pulse(time + row + col * 0.7f, 0.3f);
            if (blink > 0.4f) {
                rect(x + 6 + col * (width / 2 - 4), y + 8 + row * 12, 4, 6,
                     palette::WithAlpha(palette::ArchiveMuted, 0.4f * alpha));
            }
        }
    }

    // Contained AI lab node deep inside
    const int labX = px::snap(base.x);
    const int labY = px::snap(base.y - height * 0.65f);
    const float lr = 4.0f + labPulse * 2.0f;
    DrawCircle(labX, labY, px::snap(lr), palette::WithAlpha(palette::ResearchBlueDim, 0.8f * alpha));
    DrawCircleLines(labX, labY, px::snap(lr + 2), palette::WithAlpha(palette::ResearchBlue, 0.5f * alpha));
}

void drawFounderBust(Vector2 pos, Color color, float alpha) {
    const int x = px::snap(pos.x);
    const int y = px::snap(pos.y);
    const Color c = palette::WithAlpha(color, alpha);
    DrawCircle(x, y - 6, 4, c);           // head
    DrawRectangle(x - 4, y - 2, 8, 8, c); // shoulders
}

void drawPaperIcon(Vector2 pos, float alpha) {
    const int x = px::snap(pos.x - 8);
    const int y = px::snap(pos.y - 10);
    rect(x, y, 16, 20, palette::WithAlpha(palette::NeutralPaper, alpha));
    rect(x, y, 16, 4, palette::WithAlpha(palette::NeutralPaperBar, alpha));
    for (int i = 0; i < 3; ++i) {
        DrawLine(x + 3, y + 8 + i * 4, x + 13, y + 8 + i * 4,
                 palette::WithAlpha(palette::ArchiveMuted, 0.5f * alpha));
    }
}

void drawGpuBlock(Vector2 pos, int w, int h, Color color, float time, float heat, float alpha) {
    const int x = px::snap(pos.x - w / 2.0f);
    const int y = px::snap(pos.y - h / 2.0f);
    rect(x, y, w, h, palette::WithAlpha(color, alpha));
    rectOutline(x, y, w, h, palette::WithAlpha(WHITE, 0.2f * alpha));

    // Heat shimmer bar
    const int barH = px::snap(heat * (h - 4));
    if (barH > 0) {
        rect(x + 2, y + h - 2 - barH, w - 4, barH,
             palette::WithAlpha(palette::AlertRed, 0.4f * alpha * motion::pulse(time, 1.5f)));
    }

    // Tiny LED
    const float led = motion::pulse(time + x, 2.0f);
    DrawRectangle(x + w - 4, y + 2, 2, 2,
                  palette::WithAlpha(palette::TerminalGreen, led * alpha));
}

void drawCloudNode(Vector2 pos, int size, Color color, float time, float alpha) {
    const Color c = palette::WithAlpha(color, alpha);
    DrawCircleV({pos.x - size * 0.25f, pos.y}, size * 0.35f, c);
    DrawCircleV({pos.x + size * 0.15f, pos.y - size * 0.1f}, size * 0.4f, c);
    DrawRectangle(px::snap(pos.x - size * 0.4f), px::snap(pos.y),
                  px::snap(size * 0.8f), px::snap(size * 0.25f), c);

    // Idle pulse ring
    const float ring = size * 0.6f + motion::pulse(time, 0.5f) * 4.0f;
    DrawCircleLines(px::snap(pos.x), px::snap(pos.y), px::snap(ring),
                    palette::WithAlpha(color, 0.2f * alpha));
}

void drawChatWindow(Rectangle bounds, const char* prompt, int charsVisible, float cursorBlink,
                    float alpha) {
    const int x = px::snap(bounds.x);
    const int y = px::snap(bounds.y);
    const int w = px::snap(bounds.width);
    const int h = px::snap(bounds.height);

    rect(x, y, w, h, palette::WithAlpha(palette::ArchiveGraphite, alpha));
    rectOutline(x, y, w, h, palette::WithAlpha(palette::ResearchBlue, 0.8f * alpha));
    rect(x, y, w, 8, palette::WithAlpha(palette::ResearchBlueDim, alpha));

    // Title bar dots
    DrawRectangle(x + 4, y + 2, 2, 2, palette::WithAlpha(palette::AlertRed, alpha));
    DrawRectangle(x + 8, y + 2, 2, 2, palette::WithAlpha(palette::AlertYellow, alpha));
    DrawRectangle(x + 12, y + 2, 2, 2, palette::WithAlpha(palette::TerminalGreen, alpha));

    // Prompt line
    char buf[128] = {};
    if (prompt && charsVisible > 0) {
        std::snprintf(buf, sizeof(buf), "> %.*s", charsVisible, prompt);
    } else {
        std::snprintf(buf, sizeof(buf), "> ");
    }
    if (cursorBlink > 0.5f) std::strcat(buf, "_");
    DrawText(buf, x + 6, y + 14, 6, palette::WithAlpha(palette::TerminalGreen, alpha));
}

void drawInvestorNode(Vector2 pos, float alpha, float time) {
    const int x = px::snap(pos.x);
    const int y = px::snap(pos.y);
    DrawCircle(x, y, 5, palette::WithAlpha(palette::CapitalGold, alpha));
    DrawCircleLines(x, y, 7, palette::WithAlpha(palette::CapitalGoldDim,
                    alpha * motion::pulse(time, 1.0f) * 0.5f));
    DrawText("$", x - 2, y - 4, 6, palette::WithAlpha(BLACK, alpha * 0.8f));
}

void drawAlertPanel(Vector2 pos, int w, int h, float flash, float alpha) {
    const int x = px::snap(pos.x);
    const int y = px::snap(pos.y);
    const Color bg = palette::WithAlpha(palette::AlertRedDim, alpha * (0.5f + flash * 0.5f));
    rect(x, y, w, h, bg);
    rectOutline(x, y, w, h, palette::WithAlpha(palette::AlertRed, alpha));
    DrawText("!", x + w / 2 - 2, y + h / 2 - 4, 6, palette::WithAlpha(WHITE, alpha));
}

void drawTimelineTick(Vector2 pos, bool active, float time) {
    const int x = px::snap(pos.x);
    const int y = px::snap(pos.y);
    const int h = active ? 10 : 6;
    const Color c = active ? palette::ResearchBlue : palette::ArchiveMuted;
    DrawLine(x, y - h, x, y + h, palette::WithAlpha(c, active ? 1.0f : 0.5f));
    if (active) {
        DrawCircle(x, y, px::snap(3 + motion::pulse(time, 1.2f)),
                   palette::WithAlpha(palette::ResearchBlue, 0.8f));
    }
}

void drawLoadingRing(Vector2 center, float radius, float progress, Color color, float alpha) {
    const int segments = 24;
    const int drawn = px::snap(progress * segments);
    for (int i = 0; i < drawn; ++i) {
        const float a0 = (i / static_cast<float>(segments)) * 6.2831853f;
        const float a1 = ((i + 1) / static_cast<float>(segments)) * 6.2831853f;
        Vector2 p0 = {center.x + std::cos(a0) * radius, center.y + std::sin(a0) * radius};
        Vector2 p1 = {center.x + std::cos(a1) * radius, center.y + std::sin(a1) * radius};
        DrawLineEx(p0, p1, 2.0f, palette::WithAlpha(color, alpha));
    }
}

void drawShockwave(Vector2 center, float radius, Color color, float alpha) {
    DrawCircleLines(px::snap(center.x), px::snap(center.y), px::snap(radius),
                    palette::WithAlpha(color, alpha * 0.6f));
    DrawCircleLines(px::snap(center.x), px::snap(center.y), px::snap(radius * 0.7f),
                    palette::WithAlpha(color, alpha * 0.3f));
}

void drawDataCenterRack(Vector2 pos, int w, int h, float time, float alpha) {
    const int x = px::snap(pos.x - w / 2.0f);
    const int y = px::snap(pos.y - h / 2.0f);
    rect(x, y, w, h, palette::WithAlpha(palette::ArchiveGraphite, alpha));
    rectOutline(x, y, w, h, palette::WithAlpha(palette::ComputeGreenDim, alpha));

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 4; ++col) {
            const float led = motion::pulse(time + row + col * 0.5f, 1.8f);
            rect(x + 3 + col * (w / 4), y + 3 + row * (h / 3),
                 w / 4 - 4, h / 3 - 4,
                 palette::WithAlpha(palette::ComputeGreen, alpha * led * 0.5f));
        }
    }
}

void drawDoctrineCard(Vector2 pos, const char* label, Color accent, float alpha) {
    const int x = px::snap(pos.x - 20);
    const int y = px::snap(pos.y - 12);
    rect(x, y, 40, 24, palette::WithAlpha(palette::ArchiveGraphite, alpha));
    rect(x, y, 40, 6, palette::WithAlpha(accent, alpha));
    rectOutline(x, y, 40, 24, palette::WithAlpha(accent, 0.6f * alpha));
    if (label) {
        const int tw = MeasureText(label, 5);
        DrawText(label, x + (40 - tw) / 2, y + 10, 5, palette::WithAlpha(palette::ArchiveText, alpha));
    }
}

void drawUserDot(Vector2 pos, Color color, float alpha) {
    DrawRectangle(px::snap(pos.x), px::snap(pos.y), 1, 1, palette::WithAlpha(color, alpha));
}

void drawPipelineSegment(Vector2 from, Vector2 to, Color color, float segmentPhase, float alpha) {
    const Vector2 dir = {to.x - from.x, to.y - from.y};
    const float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len < 1.0f) return;

    const float drawLen = len * motion::clamp01(segmentPhase);
    Vector2 end = {from.x + dir.x / len * drawLen, from.y + dir.y / len * drawLen};

    // Chunky arcade conduit — thick core + outline
    DrawLineEx(from, end, 6.0f, palette::WithAlpha(color, 0.3f * alpha));
    DrawLineEx(from, end, 3.0f, palette::WithAlpha(color, alpha));

    // Flow packet
    const float packetT = motion::loop(segmentPhase * 2.0f, 1.0f);
    Vector2 pkt = {from.x + dir.x / len * len * packetT, from.y + dir.y / len * len * packetT};
    DrawRectangle(px::snap(pkt.x - 2), px::snap(pkt.y - 2), 4, 4,
                  palette::WithAlpha(WHITE, alpha));
}

} // namespace icon
