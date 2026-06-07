#include "systems/PrimitiveIcon.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace icon {

static void rect(int x, int y, int w, int h, Color c) {
    DrawRectangle(x, y, w, h, c);
}

static void rectOutline(int x, int y, int w, int h, Color c) {
    DrawRectangleLines(x, y, w, h, c);
}

static bool sameId(const char* a, const char* b) {
    return a && b && std::strcmp(a, b) == 0;
}

static bool idIs(const char* id, const char* a, const char* b = nullptr) {
    return sameId(id, a) || sameId(id, b);
}

static Color dim(Color c, float amount) {
    return palette::Lerp(c, palette::ArchiveDark, amount);
}

static void windowCluster(int x, int y, int cols, int rows, int cellW, int cellH,
                          Color lit, Color dark, float time, float alpha, int hotspotCol = -1) {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            const bool hot = (hotspotCol >= 0 && col == hotspotCol) ||
                             motion::pulse(time + row * 0.4f + col * 0.17f, 0.35f) > 0.72f;
            const Color c = hot ? lit : dark;
            rect(x + col * cellW, y + row * cellH, cellW - 1, cellH - 1,
                 palette::WithAlpha(c, alpha * (hot ? 0.55f : 0.18f)));
        }
    }
}

static void dataArtery(int x, int y, int h, Color accent, float time, float alpha) {
    rect(x, y, 1, h, palette::WithAlpha(accent, 0.14f * alpha));
    for (int i = 0; i < 5; ++i) {
        const int py = y + px::snap(motion::loop(time * (0.19f + i * 0.05f) + i * 0.13f, 1.0f) * (h - 6));
        rect(x - 1, py, 3, 2, palette::WithAlpha(accent, 0.78f * alpha));
        rect(x - 2, py + 1, 5, 1, palette::WithAlpha(accent, 0.22f * alpha));
    }
}

void drawEdgeHighlight(int x, int y, int w, int h, Color color, float alpha) {
    rect(x, y, w, 1, palette::WithAlpha(color, 0.42f * alpha));
    rect(x, y, 1, h, palette::WithAlpha(color, 0.28f * alpha));
    rect(x + w - 1, y + 1, 1, h - 1, palette::WithAlpha(color, 0.12f * alpha));
}

void drawGradientDither(Rectangle bounds, Color top, Color bottom, float strength,
                        int phase, float alpha) {
    const int x = px::snap(bounds.x);
    const int y = px::snap(bounds.y);
    const int w = px::snap(bounds.width);
    const int h = std::max(1, px::snap(bounds.height));
    const float a = std::clamp(strength, 0.0f, 1.0f) * alpha;
    for (int yy = 0; yy < h; yy += 2) {
        const float t = yy / static_cast<float>(h);
        const Color row = palette::Lerp(top, bottom, t);
        for (int xx = ((yy + phase) & 3) == 0 ? 0 : 2; xx < w; xx += 4) {
            rect(x + xx, y + yy, 1, 1, palette::WithAlpha(row, a * 0.38f));
        }
    }
}

void drawAtmosphericGlow(Rectangle bounds, Color color, float strength, float alpha) {
    const int cx = px::snap(bounds.x + bounds.width * 0.5f);
    const int cy = px::snap(bounds.y + bounds.height * 0.5f);
    const int rx = px::snap(bounds.width * 0.5f);
    const int ry = px::snap(bounds.height * 0.5f);
    for (int ring = 3; ring >= 0; --ring) {
        const float t = ring / 3.0f;
        drawDitherRect({static_cast<float>(cx - rx + ring * 3),
                        static_cast<float>(cy - ry + ring * 2),
                        static_cast<float>((rx - ring * 3) * 2),
                        static_cast<float>((ry - ring * 2) * 2)},
                       color, strength * (1.0f - t) * 0.5f, ring, alpha * 0.35f);
    }
}

void drawPixelBloom(Vector2 center, int radius, Color color, float alpha) {
    const int cx = px::snap(center.x);
    const int cy = px::snap(center.y);
    for (int r = radius; r > 0; r -= 3) {
        const float t = r / static_cast<float>(std::max(radius, 1));
        const float ringA = alpha * (1.0f - t) * (t > 0.5f ? 0.08f : 0.16f);
        DrawCircleLines(cx, cy, r, palette::WithAlpha(color, ringA));
        if (r % 6 == 0) {
            rect(cx - r / 2, cy, r, 1, palette::WithAlpha(color, ringA * 0.8f));
        }
    }
    rect(cx, cy - 1, 3, 3, palette::WithAlpha(color, alpha * 0.22f));
    DrawRectangle(cx - radius / 2, cy, radius, 1, palette::WithAlpha(color, alpha * 0.12f));
}

void drawDitherRect(Rectangle bounds, Color color, float strength, int phase, float alpha) {
    const int x = px::snap(bounds.x);
    const int y = px::snap(bounds.y);
    const int w = px::snap(bounds.width);
    const int h = px::snap(bounds.height);
    const float a = std::clamp(strength, 0.0f, 1.0f) * alpha;
    for (int yy = 0; yy < h; yy += 2) {
        for (int xx = ((yy + phase) & 3) == 0 ? 0 : 2; xx < w; xx += 4) {
            rect(x + xx, y + yy, 1, 1, palette::WithAlpha(color, a * 0.42f));
        }
    }
}

void drawMachineLabel(int x, int y, const char* label, Color accent, float alpha) {
    if (!label) return;
    const int tw = MeasureText(label, 4);
    rect(x, y, tw + 6, 8, palette::WithAlpha(palette::ArchiveDark, 0.82f * alpha));
    rect(x, y, 2, 8, palette::WithAlpha(accent, alpha));
    rect(x + 1, y + 1, tw + 4, 1, palette::WithAlpha(accent, 0.18f * alpha));
    DrawText(label, x + 4, y + 2, 4, palette::WithAlpha(palette::ArchiveText, 0.9f * alpha));
}

void drawGridBackground(float time, float alpha) {
    const int drift = px::snap(motion::loop(time * 0.02f, 1.0f) * 8.0f);
    for (int x = -8 + drift; x < px::VW; x += 16) {
        DrawLine(x, 0, x, px::VH, palette::WithAlpha(palette::ArchiveGrid, 0.55f * alpha));
    }
    for (int y = 0; y < px::VH; y += 16) {
        DrawLine(0, y, px::VW, y, palette::WithAlpha(palette::ArchiveGrid, 0.35f * alpha));
    }
}

void drawHorizonLine(int y, Color color, float alpha) {
    DrawLine(0, y, px::VW, y, palette::WithAlpha(color, alpha));
    for (int x = 0; x < px::VW; x += 8) {
        rect(x, y + 1, 3, 1, palette::WithAlpha(color, alpha * 0.12f));
    }
}

void drawMapContour(float time, float alpha) {
    const Vector2 blobs[] = {{112, 150}, {150, 176}, {124, 224}, {164, 262}, {138, 306}, {184, 338}};
    for (int i = 0; i < 6; ++i) {
        const float r = 18.0f + 3.0f * std::sin(time * 0.2f + i);
        DrawCircleV(blobs[i], r, palette::WithAlpha(palette::ArchiveGraphite, 0.32f * alpha));
        rect(px::snap(blobs[i].x - 4), px::snap(blobs[i].y), 8, 1,
             palette::WithAlpha(palette::ResearchBlueDim, 0.22f * alpha));
    }
}

void drawCRTRollback(float sceneTime, float scrub, float alpha) {
    if (scrub <= 0.01f) return;
    const int bands = px::snap(scrub * 14.0f);
    for (int i = 0; i < bands; ++i) {
        const int y = layout::CENTER_Y + px::snap(motion::loop(sceneTime * 2.0f + i * 0.08f, 1.0f)
                                                  * layout::CENTER_H);
        const int offset = px::snap(std::sin(sceneTime * 4.0f + i) * scrub * 8.0f);
        DrawRectangle(offset, y, px::VW - std::abs(offset) * 2, 2,
                      palette::WithAlpha(palette::CapitalGold, alpha * scrub * 0.14f));
    }
    drawDitherRect({0, static_cast<float>(layout::CENTER_Y), static_cast<float>(px::VW),
                    static_cast<float>(layout::CENTER_H)},
                   palette::ResearchBlue, scrub * 0.12f, px::snap(sceneTime * 12.0f), alpha);
}

void drawSyncWave(int x, int y, int w, float time, Color color, float alpha) {
    const int waveX = x + px::snap(motion::loop(time * 0.45f, 1.0f) * w);
    rect(waveX, y, 4, 3, palette::WithAlpha(color, 0.65f * alpha));
    rect(waveX - 6, y + 1, 3, 1, palette::WithAlpha(color, 0.22f * alpha));
    rect(waveX + 5, y + 1, 3, 1, palette::WithAlpha(color, 0.22f * alpha));
}

void drawInstitutionTower(Vector2 base, int width, int height, Color body, Color accent,
                          float time, float labPulse, float alpha) {
    drawInstitutionTowerEx(base, width, height, body, accent, nullptr, time, labPulse, alpha);
}

void drawOpenAINode(Vector2 pos, float size, OpenAIEvolution phase, float time, float alpha) {
    const int cx = px::snap(pos.x);
    const int cy = px::snap(pos.y);
    const int s = px::snap(size);
    const float pulse = motion::pulse(time, 0.5f);

    switch (phase) {
        case OpenAIEvolution::Research:
            // PHASE 1 — RESEARCH NODE: Small, clean, minimal, academic. Soft blue pulse.
            drawPixelBloom(pos, s + 4, palette::ResearchBlue, alpha * 0.4f);
            DrawCircle(cx, cy, px::snap(s * 0.4f + pulse * 2.0f), palette::WithAlpha(palette::ResearchBlue, alpha * 0.85f));
            DrawCircleLines(cx, cy, px::snap(s * 0.6f + pulse * 1.0f), palette::WithAlpha(palette::ResearchBlue, alpha * 0.5f));
            // Academic rays
            for (int i = 0; i < 4; i++) {
                const float a = time * 0.15f + i * 1.57f;
                rect(cx + px::snap(std::cos(a) * s * 0.8f) - 1, cy + px::snap(std::sin(a) * s * 0.8f) - 1, 2, 2, palette::WithAlpha(palette::ResearchBlue, alpha * 0.4f));
            }
            break;

        case OpenAIEvolution::Compute:
            // PHASE 2 — COMPUTE ERA: Larger, denser, infrastructural. GPU tendrils.
            drawPixelBloom(pos, s + 8, palette::GPUPurple, alpha * 0.35f);
            rect(cx - s / 2, cy - s / 2, s, s, palette::WithAlpha(palette::ArchiveGraphite, alpha * 0.95f));
            rectOutline(cx - s / 2, cy - s / 2, s, s, palette::WithAlpha(palette::GPUPurple, alpha * 0.8f));
            // Internal core
            DrawCircle(cx, cy, px::snap(s * 0.25f + pulse * 2.0f), palette::WithAlpha(palette::GPUPurple, alpha));
            // Infrastructure tendrils
            for (int i = 0; i < 6; i++) {
                const float a = i * 1.047f + time * 0.4f;
                const int tx = cx + px::snap(std::cos(a) * s * 0.7f);
                const int ty = cy + px::snap(std::sin(a) * s * 0.7f);
                rect(tx - 2, ty - 2, 4, 4, palette::WithAlpha(palette::ComputeGreenDim, alpha * 0.6f));
                DrawLine(cx, cy, tx, ty, palette::WithAlpha(palette::GPUPurple, alpha * 0.3f));
            }
            break;

        case OpenAIEvolution::ChatGPT:
            // PHASE 3 — CHATGPT ERA: Bright, centralized, public-facing. White terminal energy.
            drawPixelBloom(pos, s + 12, palette::TerminalWhite, alpha * 0.45f);
            drawAtmosphericGlow({pos.x - s, pos.y - s, size * 2, size * 2}, palette::TerminalWhite, 0.5f, alpha * 0.4f);
            DrawCircle(cx, cy, px::snap(s * 0.5f + pulse * 3.0f), palette::WithAlpha(palette::TerminalWhite, alpha));
            DrawCircleLines(cx, cy, px::snap(s * 0.8f), palette::WithAlpha(palette::TerminalWhite, alpha * 0.6f));
            // Public signal flood
            for (int i = 0; i < 12; i++) {
                const float a = i * 0.523f + time * 1.2f;
                const float r = s * 0.9f + motion::loop(time * 2.0f + i * 0.1f, 1.0f) * 20.0f;
                rect(cx + px::snap(std::cos(a) * r), cy + px::snap(std::sin(a) * r), 2, 2, palette::WithAlpha(palette::TerminalWhite, alpha * (1.0f - (r - s) / 20.0f)));
            }
            break;

        case OpenAIEvolution::Nexus:
            // PHASE 4 — AI RACE CENTER: Civilization-scale intelligence nexus. Gravitational.
            drawPixelBloom(pos, s + 24, palette::ResearchBlue, alpha * 0.5f);
            drawAtmosphericGlow({pos.x - s * 2, pos.y - s * 2, size * 4, size * 4}, palette::ResearchBlue, 0.6f, alpha * 0.5f);
            // Multi-layered nexus rings
            for (int i = 0; i < 3; i++) {
                const float r = s * (0.6f + i * 0.4f) + pulse * 4.0f;
                const float a = time * (0.5f + i * 0.3f);
                DrawCircleLines(cx, cy, px::snap(r), palette::WithAlpha(palette::ResearchBlue, alpha * (0.8f - i * 0.2f)));
                // Orbiting satellites
                rect(cx + px::snap(std::cos(a) * r) - 2, cy + px::snap(std::sin(a) * r) - 2, 4, 4, palette::WithAlpha(palette::SignalWhite, alpha));
            }
            DrawCircle(cx, cy, px::snap(s * 0.4f), palette::WithAlpha(palette::ResearchBlue, alpha));
            break;
    }
}

void drawInstitutionTowerEx(Vector2 base, int width, int height, Color body, Color accent,
                            const char* identity, float time, float labPulse, float alpha,
                            OpenAIEvolution phase) {
    const int x = px::snap(base.x - width / 2.0f);
    const int y = px::snap(base.y - height);
    const Color fill = palette::WithAlpha(dim(body, 0.28f), 0.74f * alpha);
    const Color edge = palette::WithAlpha(accent, 0.94f * alpha);
    const float pulse = motion::pulse(time, 0.75f);
    const bool google = idIs(identity, "GOOGLE", "DEEPMIND");
    const bool meta = idIs(identity, "META");
    const bool msft = idIs(identity, "MSFT", "MICROSOFT");
    const bool amazon = idIs(identity, "AMZN", "AMAZON");
    const bool nvidia = idIs(identity, "NVIDIA");
    const bool openai = idIs(identity, "OPENAI");

    drawPixelBloom({base.x, base.y - height * 0.55f}, width + height / 5, accent, alpha * 0.32f);
    drawAtmosphericGlow({static_cast<float>(x - 4), static_cast<float>(y),
                         static_cast<float>(width + 8), static_cast<float>(height)},
                        accent, 0.35f, alpha * 0.4f);

    if (google) {
        rect(x + 2, y + 14, width - 4, height - 14, fill);
        rect(x + 6, y, width - 12, 16, palette::WithAlpha(dim(body, 0.06f), 0.8f * alpha));
        rect(x + width / 2 - 8, y + 2, 16, 12, palette::WithAlpha(palette::InstGoogle, 0.35f * alpha));
        drawEdgeHighlight(x + 2, y + 14, width - 4, height - 14, edge, alpha * 0.5f);
        rectOutline(x + 2, y + 14, width - 4, height - 14, edge);
        windowCluster(x + 10, y + 28, 3, std::max(3, height / 28), 7, 8,
                      palette::ArchiveText, palette::ArchiveDark, time, alpha, 1);
        const Color lanes[] = {palette::ResearchBlue, palette::InstGoogle, palette::AlertYellow,
                               palette::ComputeGreen};
        for (int i = 0; i < 4; ++i) {
            const int yy = y + 22 + i * std::max(11, height / 9);
            rect(x + 8, yy, width - 16, 2,
                 palette::WithAlpha(lanes[i], (0.32f + pulse * 0.28f) * alpha));
            rect(x + 8 + px::snap(motion::loop(time + i * 0.2f, 1.0f) * (width - 20)), yy - 1, 4, 4,
                 palette::WithAlpha(lanes[i], 0.55f * alpha));
        }
        dataArtery(x + width - 6, y + 20, height - 32, palette::ResearchBlue, time, alpha);
    } else if (msft) {
        rect(x, y + 8, width, height - 8, fill);
        rect(x + 2, y, width / 2 - 4, 18, palette::WithAlpha(dim(body, 0.04f), 0.82f * alpha));
        rect(x + width / 2 + 2, y + 2, width / 2 - 4, 14, palette::WithAlpha(dim(body, 0.16f), 0.82f * alpha));
        rect(x + width / 2 - 1, y + 20, 2, height - 22, palette::WithAlpha(palette::CloudViolet, 0.5f * alpha));
        drawEdgeHighlight(x, y + 8, width, height - 8, edge, alpha * 0.45f);
        rectOutline(x, y + 8, width, height - 8, edge);
        for (int mod = 0; mod < 3; ++mod) {
            rect(x + 4 + mod * (width / 3), y + 12, width / 3 - 6, 8,
                 palette::WithAlpha(palette::CloudVioletDim, 0.28f * alpha));
        }
        for (int yy = y + 26; yy < y + height - 6; yy += 14) {
            rect(x + 5, yy, width - 10, 2, palette::WithAlpha(palette::ArchiveMuted, 0.24f * alpha));
            rect(x + 8, yy + 4, width - 16, 6, palette::WithAlpha(palette::ArchiveDark, 0.35f * alpha));
        }
    } else if (meta) {
        rect(x + 3, y, width - 6, height, fill);
        drawEdgeHighlight(x + 3, y, width - 6, height, edge, alpha * 0.4f);
        rectOutline(x + 3, y, width - 6, height, edge);
        const int cx = x + width / 2;
        const int cy = y + height / 2;
        for (int i = 0; i < 8; ++i) {
            const int nx = cx + px::snap(std::cos(i * 0.785f) * (width / 3));
            const int ny = cy + px::snap(std::sin(i * 0.785f) * (height / 4));
            DrawCircle(nx, ny, 2, palette::WithAlpha(palette::InstMeta, 0.65f * alpha));
            DrawLine(nx, ny, cx, cy, palette::WithAlpha(palette::InstMeta, 0.2f * alpha));
        }
        DrawCircleLines(cx, cy, width / 3, palette::WithAlpha(palette::InstMeta, 0.28f * alpha));
        windowCluster(x + 8, y + 12, 2, std::max(4, height / 22), 8, 10,
                      palette::InstMeta, palette::ArchiveDark, time, alpha);
    } else if (amazon) {
        rect(x + 2, y + 14, width - 4, height - 14, fill);
        rect(x + 6, y, width - 12, 16, palette::WithAlpha(dim(body, 0.04f), 0.8f * alpha));
        drawEdgeHighlight(x + 2, y + 14, width - 4, height - 14, edge, alpha * 0.42f);
        rectOutline(x + 2, y + 14, width - 4, height - 14, edge);
        for (int yy = y + 30; yy < y + height - 8; yy += 14) {
            rect(x + 5, yy, width - 10, 4, palette::WithAlpha(palette::CapitalGold, 0.16f * alpha));
            rect(x + 7, yy + 1, width - 14, 1, palette::WithAlpha(palette::ArchiveText, 0.1f * alpha));
        }
        DrawLine(x + 8, y + height - 8, x + width / 2, y + height - 14,
                 palette::WithAlpha(palette::CapitalGold, 0.5f * alpha));
        DrawLine(x + width - 8, y + height - 8, x + width / 2, y + height - 14,
                 palette::WithAlpha(palette::CapitalGold, 0.5f * alpha));
    } else if (nvidia) {
        rect(x - 2, y, width + 4, height, palette::WithAlpha(dim(palette::ArchiveGraphite, 0.02f), 0.94f * alpha));
        rectOutline(x - 2, y, width + 4, height, edge);
        rect(x + 2, y + 4, width - 4, height - 8, palette::WithAlpha(dim(body, 0.34f), 0.64f * alpha));
        for (int rack = 0; rack < std::max(4, height / 22); ++rack) {
            const int yy = y + 8 + rack * ((height - 16) / std::max(4, height / 22));
            rect(x + 5, yy, width - 10, 8, palette::WithAlpha(palette::ArchiveDark, 0.88f * alpha));
            for (int blade = 0; blade < 5; ++blade) {
                rect(x + 8 + blade * ((width - 16) / 5), yy + 2, 3, 4,
                     palette::WithAlpha(palette::ComputeGreen,
                                        (0.2f + motion::pulse(time + rack + blade, 1.6f) * 0.35f) * alpha));
            }
            drawSyncWave(x + 6, yy + 6, width - 12, time + rack * 0.3f, palette::TerminalGreen, alpha);
        }
        rect(x - 5, y + 12, 4, height - 24, palette::WithAlpha(palette::ComputeGreenDim, 0.55f * alpha));
        rect(x + width + 1, y + 12, 4, height - 24, palette::WithAlpha(palette::ComputeGreenDim, 0.55f * alpha));
        dataArtery(x + width / 2, y + 6, height - 12, palette::ComputeGreen, time, alpha);
    } else if (openai) {
        drawOpenAINode({base.x, base.y - height / 2.0f}, width, phase, time, alpha);
    } else {
        rect(x, y, width, height, fill);
        drawEdgeHighlight(x, y, width, height, edge, alpha * 0.35f);
        rectOutline(x, y, width, height, edge);
        windowCluster(x + 6, y + 10, 2, std::max(3, height / 24), 6, 7,
                      palette::ArchiveText, palette::ArchiveDark, time, alpha);
    }

    const int detailStep = std::max(6, height / 14);
    for (int yy = y + 12; yy < y + height - 6; yy += detailStep) {
        const float blink = motion::pulse(time + yy * 0.11f, 0.42f);
        const int colX = x + 5 + ((yy / detailStep) % 4) * std::max(4, width / 5);
        rect(colX, yy, std::max(2, width / 8), 1,
             palette::WithAlpha(palette::ArchiveText, (0.08f + blink * 0.16f) * alpha));
    }

    if (!openai) {
        const int arteryX = x + width / 2 + ((google || meta) ? px::snap(std::sin(time * 1.7f) * 2.0f) : 0);
        dataArtery(arteryX, y + 10, height - 20, accent, time, alpha);
    }

    const int labX = px::snap(base.x);
    const int labY = px::snap(base.y - height * 0.68f);
    const float lr = 3.0f + labPulse * 3.0f;
    drawGradientDither({static_cast<float>(x), static_cast<float>(y), static_cast<float>(width),
                        static_cast<float>(height / 3)},
                       accent, palette::ArchiveDark, 0.1f, px::snap(time * 8.0f), alpha);
    DrawCircle(labX, labY, px::snap(lr), palette::WithAlpha(palette::ResearchBlueDim, 0.82f * alpha));
    DrawCircleLines(labX, labY, px::snap(lr + 2), palette::WithAlpha(palette::ResearchBlue, 0.55f * alpha));
    drawMachineLabel(x + 2, y + height - 9, identity ? identity : "LAB", accent, alpha * 0.75f);
}

void drawFounderBust(Vector2 pos, Color color, float alpha) {
    drawFounderBustEx(pos, nullptr, color, 0.0f, alpha);
}

void drawFounderBustEx(Vector2 pos, const char* identity, Color color, float time, float alpha) {
    const int x = px::snap(pos.x);
    const int y = px::snap(pos.y);
    const Color c = palette::WithAlpha(color, alpha);
    const Color shadow = palette::WithAlpha(dim(color, 0.35f), 0.7f * alpha);

    int shoulderW = 10;
    int headW = 6;
    int headH = 7;
    int tilt = 0;
    int lean = 0;

    if (identity) {
        if (sameId(identity, "ALTMAN")) { shoulderW = 11; lean = 1; tilt = 1; }
        else if (sameId(identity, "MUSK")) { shoulderW = 13; headW = 7; lean = -1; }
        else if (sameId(identity, "BROCKMAN")) { headH = 9; lean = 0; tilt = -1; }
        else if (sameId(identity, "SUTSKEVER")) { headH = 8; tilt = 1; lean = 2; }
        else if (sameId(identity, "HOFFMAN")) { shoulderW = 12; headW = 5; }
        else { tilt = static_cast<int>(identity[0]) % 3 - 1; }
    }

    drawPixelBloom({static_cast<float>(x), static_cast<float>(y - 6)}, 14, color, alpha * 0.28f);
    rect(x - shoulderW / 2, y, shoulderW, 8, shadow);
    drawEdgeHighlight(x - shoulderW / 2, y, shoulderW, 8, color, alpha * 0.35f);
    rect(x - headW / 2 + tilt + lean, y - headH - 2, headW, headH, c);
    rect(x - headW / 2 + tilt + lean, y - headH - 4, headW - 2, 2,
         palette::WithAlpha(palette::ArchiveText, 0.2f * alpha));
    rect(x - shoulderW / 2 + 1, y + 7, shoulderW - 2, 2, palette::WithAlpha(color, 0.38f * alpha));
    rect(x + shoulderW / 2 - 3 + lean, y - headH + 2, 1, 5,
         palette::WithAlpha(color, motion::pulse(time + x, 1.0f) * 0.65f * alpha));

    if (identity) {
        const int tw = MeasureText(identity, 4);
        DrawText(identity, x - tw / 2, y + 12, 4, palette::WithAlpha(palette::ArchiveText, 0.72f * alpha));
    }
}

void drawPaperIcon(Vector2 pos, float alpha) {
    const int x = px::snap(pos.x - 8);
    const int y = px::snap(pos.y - 10);
    rect(x + 1, y + 1, 15, 20, palette::WithAlpha(BLACK, 0.22f * alpha));
    rect(x, y, 15, 19, palette::WithAlpha(palette::NeutralPaper, 0.88f * alpha));
    rect(x, y, 15, 4, palette::WithAlpha(palette::NeutralPaperBar, alpha));
    drawEdgeHighlight(x, y, 15, 19, palette::NeutralPaperBar, alpha * 0.4f);
    rect(x + 12, y + 4, 3, 3, palette::WithAlpha(palette::ArchiveMuted, 0.38f * alpha));
    for (int i = 0; i < 4; ++i) {
        DrawLine(x + 3, y + 7 + i * 3, x + 12 - (i % 2) * 2, y + 7 + i * 3,
                 palette::WithAlpha(palette::ArchiveMuted, 0.52f * alpha));
    }
}

void drawGpuBlock(Vector2 pos, int w, int h, Color color, float time, float heat, float alpha) {
    const int x = px::snap(pos.x - w / 2.0f);
    const int y = px::snap(pos.y - h / 2.0f);
    rect(x + 1, y + 2, w, h, palette::WithAlpha(BLACK, 0.4f * alpha));
    rect(x, y + 1, w, h - 1, palette::WithAlpha(palette::ArchiveGraphite, 0.95f * alpha));
    rect(x + 1, y, w - 2, 4, palette::WithAlpha(color, 0.85f * alpha));
    drawEdgeHighlight(x, y + 1, w, h - 1, color, alpha * 0.5f);
    rectOutline(x, y, w, h, palette::WithAlpha(palette::ArchiveText, 0.28f * alpha));

    // Industrial cooling fins
    for (int fin = 0; fin < 5; ++fin) {
        rect(x + 3, y + 6 + fin * 2, w - 6, 1, palette::WithAlpha(palette::ArchiveDark, 0.6f * alpha));
    }

    const int barH = px::snap(heat * (h - 6));
    if (barH > 0) {
        // Compute heat signature
        drawGradientDither({static_cast<float>(x + 3), static_cast<float>(y + h - 2 - barH),
                            static_cast<float>(w - 6), static_cast<float>(barH)},
                           palette::AlertRed, palette::AlertRedDim, 0.65f,
                           px::snap(time * 12.0f), alpha * motion::pulse(time, 2.0f));
        // Heat distortion
        for (int i = 0; i < 2; i++) {
            const float heatRise = motion::loop(time * 0.8f + i * 0.5f, 1.0f);
            rect(x + 4 + i * (w / 2), y - 4 - px::snap(heatRise * 12.0f), 2, 4,
                 palette::WithAlpha(palette::AlertRed, (1.0f - heatRise) * 0.4f * heat * alpha));
        }
    }

    // Synchronized status LEDs
    for (int led = 0; led < 3; ++led) {
        const float ledOn = motion::pulse(time + led * 0.45f, 1.8f);
        rect(x + 4 + led * 3, y + 2, 2, 2,
             palette::WithAlpha(palette::TerminalGreen, ledOn * alpha));
    }
}

void drawCloudNode(Vector2 pos, int size, Color color, float time, float alpha) {
    const Color c = palette::WithAlpha(dim(color, 0.14f), 0.84f * alpha);
    drawPixelBloom(pos, size, color, alpha * 0.45f);
    DrawCircleV({pos.x - size * 0.25f, pos.y}, size * 0.35f, c);
    DrawCircleV({pos.x + size * 0.15f, pos.y - size * 0.1f}, size * 0.4f, c);
    DrawRectangle(px::snap(pos.x - size * 0.45f), px::snap(pos.y),
                  px::snap(size * 0.9f), px::snap(size * 0.28f), c);
    DrawRectangle(px::snap(pos.x - size * 0.35f), px::snap(pos.y + 2),
                  px::snap(size * 0.7f), 2, palette::WithAlpha(color, 0.4f * alpha));
    drawEdgeHighlight(px::snap(pos.x - size * 0.35f), px::snap(pos.y + 2),
                      px::snap(size * 0.7f), 2, color, alpha);

    const float ring = size * 0.6f + motion::pulse(time, 0.5f) * 4.0f;
    DrawCircleLines(px::snap(pos.x), px::snap(pos.y), px::snap(ring),
                    palette::WithAlpha(color, 0.22f * alpha));
}

void drawChatWindow(Rectangle bounds, const char* prompt, int charsVisible, float cursorBlink,
                    float alpha) {
    const int x = px::snap(bounds.x);
    const int y = px::snap(bounds.y);
    const int w = px::snap(bounds.width);
    const int h = px::snap(bounds.height);

    // Terminal Divinity: extreme restraint, immaculate spacing, machine authority
    drawPixelBloom({bounds.x + bounds.width * 0.5f, bounds.y + bounds.height * 0.45f},
                   px::snap(bounds.width * 0.5f), palette::TerminalWhite, alpha * 0.35f);
    drawAtmosphericGlow(bounds, palette::TerminalWhite, 0.6f, alpha * 0.45f);

    rect(x + 8, y + 8, w, h, palette::WithAlpha(BLACK, 0.5f * alpha));
    rect(x, y, w, h, palette::WithAlpha(palette::ArchiveDark, 0.99f * alpha));
    drawEdgeHighlight(x, y, w, h, palette::TerminalWhite, alpha * 0.7f);
    rectOutline(x, y, w, h, palette::WithAlpha(palette::TerminalWhite, 0.85f * alpha));

    // Immaculate header
    rect(x, y, w, 18, palette::WithAlpha(palette::ArchiveGraphite, 0.95f * alpha));
    rect(x, y + 18, w, 1, palette::WithAlpha(palette::TerminalWhite, 0.35f * alpha));
    DrawText("TERMINAL_INTERFACE // WORLD_CHANGE_SIGNAL", x + 12, y + 6, 4,
             palette::WithAlpha(palette::TerminalWhite, 0.9f * alpha));

    // Spacing for authority
    const int promptY = y + 32;
    const int promptH = 32;
    rect(x + 12, promptY, w - 24, promptH, palette::WithAlpha(palette::ArchiveDark, 0.85f * alpha));
    rectOutline(x + 12, promptY, w - 24, promptH, palette::WithAlpha(palette::TerminalWhite, 0.25f * alpha));

    char buf[128] = {};
    if (prompt && charsVisible > 0) {
        std::snprintf(buf, sizeof(buf), "> %.*s", charsVisible, prompt);
    } else {
        std::snprintf(buf, sizeof(buf), "> ");
    }
    if (cursorBlink > 0.5f) std::strcat(buf, "_");
    DrawText(buf, x + 24, promptY + 12, 6, palette::WithAlpha(palette::TerminalWhite, alpha));

    // Token energy lines
    for (int i = 0; i < 6; ++i) {
        const int yy = y + h - 48 + i * 10;
        const float activeLine = motion::pulse(cursorBlink + i * 0.3f, 1.5f);
        rect(x + 24, yy, w - 48 - (i % 2) * 32, 2,
             palette::WithAlpha(palette::TerminalGreen, (0.15f + activeLine * 0.15f) * alpha));
        if (activeLine > 0.8f) {
            // Signal flare
            drawPixelBloom({(float)x + 24 + (w - 48 - (i % 2) * 32), (float)yy + 1}, 8, palette::TerminalGreen, alpha * 0.4f);
        }
    }
    
    drawMachineLabel(x + w - 64, y + 6, "DIVINE_V1", palette::TerminalWhite, alpha * 0.85f);
}

void drawTokenStream(Rectangle bounds, float activation, Color accent, float time, float alpha) {
    const int x = px::snap(bounds.x);
    const int y = px::snap(bounds.y);
    const int w = px::snap(bounds.width);
    const float active = motion::clamp01(activation);
    for (int row = 0; row < 10; ++row) {
        const float rowT = motion::smoothstep(row * 0.05f, row * 0.05f + 0.3f, active);
        const int yy = y + 38 + row * 8;
        const int len = px::snap((w - 20 - (row % 4) * 12) * rowT);
        if (len <= 0) continue;
        rect(x + 10, yy, len, 2,
             palette::WithAlpha(accent, (0.32f + motion::pulse(time + row, 1.6f) * 0.24f) * alpha));
        const int packet = x + 10 + px::snap(motion::loop(time * 0.85f + row * 0.11f, 1.0f) * std::max(1, len));
        rect(packet, yy - 1, 2, 4, palette::WithAlpha(palette::TerminalWhite, alpha * rowT));
        if (row % 3 == 0) {
            rect(packet + 4, yy, 3, 1, palette::WithAlpha(accent, 0.35f * alpha * rowT));
        }
    }
}

void drawInvestorNode(Vector2 pos, float alpha, float time) {
    const int x = px::snap(pos.x);
    const int y = px::snap(pos.y);
    DrawCircle(x, y, 5, palette::WithAlpha(palette::CapitalGold, alpha));
    DrawCircleLines(x, y, 7, palette::WithAlpha(palette::CapitalGoldDim,
                    alpha * motion::pulse(time, 1.0f) * 0.55f));
    DrawText("$", x - 2, y - 4, 6, palette::WithAlpha(BLACK, alpha * 0.85f));
}

void drawAlertPanel(Vector2 pos, int w, int h, float flash, float alpha) {
    const int x = px::snap(pos.x);
    const int y = px::snap(pos.y);
    const Color bg = palette::WithAlpha(palette::AlertRedDim, alpha * (0.52f + flash * 0.48f));
    rect(x, y, w, h, bg);
    drawEdgeHighlight(x, y, w, h, palette::AlertRed, alpha);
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
                   palette::WithAlpha(palette::ResearchBlue, 0.82f));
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
    for (int ring = 0; ring < 3; ++ring) {
        const float r = radius * (1.0f - ring * 0.22f);
        DrawCircleLines(px::snap(center.x), px::snap(center.y), px::snap(r),
                        palette::WithAlpha(color, alpha * (0.5f - ring * 0.12f)));
    }
    drawDitherRect({center.x - radius * 0.3f, center.y - radius * 0.1f,
                    radius * 0.6f, radius * 0.2f},
                   color, 0.25f, px::snap(radius), alpha * 0.4f);
}

void drawDataCenterRack(Vector2 pos, int w, int h, float time, float alpha) {
    const int x = px::snap(pos.x - w / 2.0f);
    const int y = px::snap(pos.y - h / 2.0f);
    drawPixelBloom(pos, std::max(w, h) / 2 + 12, palette::ComputeGreen, alpha * 0.35f);
    drawAtmosphericGlow({pos.x - w / 2 - 8, pos.y - h / 2 - 8, (float)w + 16, (float)h + 16}, palette::ComputeGreen, 0.3f, alpha * 0.4f);

    rect(x + 6, y + 6, w, h, palette::WithAlpha(BLACK, 0.45f * alpha)); // Heavy monolith shadow
    rect(x, y, w, h, palette::WithAlpha(palette::ArchiveGraphite, 0.98f * alpha));
    drawEdgeHighlight(x, y, w, h, palette::ComputeGreen, alpha * 0.6f);
    rectOutline(x, y, w, h, palette::WithAlpha(palette::ComputeGreenDim, 0.85f * alpha));

    // Cooling stacks / Server canyons
    for (int stack = 0; stack < 2; stack++) {
        const int sx = x + 6 + stack * (w / 2 - 2);
        rect(sx, y + 4, w / 2 - 10, h - 8, palette::WithAlpha(palette::ArchiveDark, 0.95f * alpha));
        for (int blade = 0; blade < 8; ++blade) {
            const int by = y + 10 + blade * ((h - 24) / 8);
            rect(sx + 4, by, w / 2 - 18, 4, palette::WithAlpha(palette::ArchiveGraphite, 0.85f * alpha));
            // Machine life - server LEDs
            for (int led = 0; led < 4; led++) {
                const float blink = motion::pulse(time + blade + led * 0.33f, 2.5f);
                rect(sx + 8 + led * 4, by + 1, 2, 2, palette::WithAlpha(palette::ComputeGreen, alpha * blink));
            }
        }
    }

    // Industrial conduits & Infrastructure veins
    for (int conduit = 0; conduit < 4; conduit++) {
        const int cx = x + 12 + conduit * (w / 4);
        const float flow = motion::loop(time * 0.6f + conduit * 0.25f, 1.0f);
        rect(cx, y + h, 2, 16, palette::WithAlpha(palette::ComputeGreenDim, 0.4f * alpha));
        rect(cx - 1, y + h + px::snap(flow * 12), 4, 3, palette::WithAlpha(palette::TerminalGreen, alpha));
    }

    // Thermal bars (Heat towers)
    for (int tower = 0; tower < 3; tower++) {
        const float heat = 0.4f + 0.6f * motion::pulse(time + tower, 1.2f);
        const int th = px::snap(heat * 24.0f);
        rect(x + w + 4, y + 10 + tower * 30, 4, 24, palette::WithAlpha(palette::ArchiveDark, 0.8f * alpha));
        rect(x + w + 4, y + 10 + tower * 30 + (24 - th), 4, th, palette::WithAlpha(palette::AlertRed, alpha * 0.7f));
    }
}

void drawDoctrineCard(Vector2 pos, const char* label, Color accent, float alpha) {
    const int x = px::snap(pos.x - 20);
    const int y = px::snap(pos.y - 12);
    rect(x + 1, y + 1, 40, 24, palette::WithAlpha(BLACK, 0.24f * alpha));
    rect(x, y, 40, 24, palette::WithAlpha(palette::ArchiveGraphite, 0.95f * alpha));
    rect(x, y, 40, 6, palette::WithAlpha(accent, alpha));
    drawEdgeHighlight(x, y, 40, 24, accent, alpha * 0.45f);
    rectOutline(x, y, 40, 24, palette::WithAlpha(accent, 0.62f * alpha));
    rect(x + 4, y + 18, 32, 1, palette::WithAlpha(accent, 0.2f * alpha));
    if (label) {
        const int tw = MeasureText(label, 5);
        DrawText(label, x + (40 - tw) / 2, y + 10, 5, palette::WithAlpha(palette::ArchiveText, alpha));
    }
}

void drawUserDot(Vector2 pos, Color color, float alpha) {
    DrawRectangle(px::snap(pos.x), px::snap(pos.y), 1, 1, palette::WithAlpha(color, alpha));
    if (alpha > 0.6f) {
        DrawRectangle(px::snap(pos.x) - 1, px::snap(pos.y), 1, 1,
                      palette::WithAlpha(color, alpha * 0.35f));
    }
}

void drawPipelineSegment(Vector2 from, Vector2 to, Color color, float segmentPhase, float alpha) {
    const Vector2 dir = {to.x - from.x, to.y - from.y};
    const float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len < 1.0f) return;

    const Vector2 unit = {dir.x / len, dir.y / len};
    const float progress = motion::clamp01(segmentPhase);
    const float drawLen = len * progress;
    Vector2 end = {from.x + unit.x * drawLen, from.y + unit.y * drawLen};

    DrawLineEx(from, end, 8.0f, palette::WithAlpha(BLACK, 0.24f * alpha));
    DrawLineEx(from, end, 6.0f, palette::WithAlpha(dim(color, 0.38f), 0.55f * alpha));
    DrawLineEx(from, end, 2.0f, palette::WithAlpha(color, alpha));

    const int segments = 10;
    for (int i = 0; i < segments; ++i) {
        const float t0 = i / static_cast<float>(segments);
        if (t0 > progress) break;
        Vector2 p = {from.x + unit.x * len * t0, from.y + unit.y * len * t0};
        const float hot = motion::pulse(segmentPhase + i * 0.15f, 1.2f);
        DrawRectangle(px::snap(p.x - 2), px::snap(p.y - 2), 4, 4,
                      palette::WithAlpha(color, (0.22f + hot * 0.38f) * alpha));
    }

    const float packetT = motion::loop(segmentPhase * 2.0f, 1.0f);
    Vector2 pkt = {from.x + dir.x / len * len * packetT, from.y + dir.y / len * len * packetT};
    DrawRectangle(px::snap(pkt.x - 2), px::snap(pkt.y - 2), 4, 4,
                  palette::WithAlpha(palette::TerminalWhite, alpha));
    drawPixelBloom(pkt, 6, color, alpha * 0.35f);
}

} // namespace icon
