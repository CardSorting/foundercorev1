#pragma once
// Pixel-perfect primitive icons — procedural sprite-like shapes from rectangles/lines.

#include "raylib.h"

namespace icon {

void drawInstitutionTower(Vector2 base, int width, int height, Color body, Color accent,
                          float time, float labPulse, float alpha = 1.0f);

enum class OpenAIEvolution {
    Research,   // Phase 1: Small, clean, academic
    Compute,    // Phase 2: Denser, infrastructural, GPU tendrils
    ChatGPT,    // Phase 3: Bright, centralized, white terminal energy
    Nexus       // Phase 4: Civilization-scale intelligence nexus
};

void drawOpenAINode(Vector2 pos, float size, OpenAIEvolution phase, float time, float alpha = 1.0f);

void drawInstitutionTowerEx(Vector2 base, int width, int height, Color body, Color accent,
                            const char* identity, float time, float labPulse,
                            float alpha = 1.0f, OpenAIEvolution phase = OpenAIEvolution::Research);

void drawFounderBust(Vector2 pos, Color color, float alpha = 1.0f);

void drawFounderBustEx(Vector2 pos, const char* identity, Color color,
                       float time, float alpha = 1.0f);

void drawPaperIcon(Vector2 pos, float alpha = 1.0f);

void drawGpuBlock(Vector2 pos, int w, int h, Color color, float time, float heat = 0.0f,
                  float alpha = 1.0f);

void drawCloudNode(Vector2 pos, int size, Color color, float time, float alpha = 1.0f);

void drawChatWindow(Rectangle bounds, const char* prompt, int charsVisible,
                    float cursorBlink, float time, float alpha = 1.0f);

void drawTokenStream(Rectangle bounds, float activation, Color accent,
                     float time, float alpha = 1.0f);

void drawInvestorNode(Vector2 pos, float alpha, float time);

void drawAlertPanel(Vector2 pos, int w, int h, float flash, float alpha = 1.0f);

void drawTimelineTick(Vector2 pos, bool active, float time);

void drawLoadingRing(Vector2 center, float radius, float progress, Color color, float alpha = 1.0f);

void drawShockwave(Vector2 center, float radius, Color color, float alpha);

void drawDataCenterRack(Vector2 pos, int w, int h, float time, float alpha = 1.0f);

void drawDoctrineCard(Vector2 pos, const char* label, Color accent, float alpha = 1.0f);

void drawUserDot(Vector2 pos, Color color, float alpha);

void drawPipelineSegment(Vector2 from, Vector2 to, Color color, float segmentPhase, float alpha);

void drawPixelBloom(Vector2 center, int radius, Color color, float alpha = 1.0f);

void drawDitherRect(Rectangle bounds, Color color, float strength, int phase, float alpha = 1.0f);

void drawMachineLabel(int x, int y, const char* label, Color accent, float alpha = 1.0f);

void drawGridBackground(float time, float alpha = 1.0f);

void drawHorizonLine(int y, Color color, float alpha = 1.0f);

void drawMapContour(float time, float alpha = 1.0f);

void drawGradientDither(Rectangle bounds, Color top, Color bottom, float strength,
                        int phase, float alpha = 1.0f);

void drawAtmosphericGlow(Rectangle bounds, Color color, float strength, float alpha = 1.0f);

void drawEdgeHighlight(int x, int y, int w, int h, Color color, float alpha = 1.0f);

void drawCRTRollback(float sceneTime, float scrub, float alpha);

void drawSyncWave(int x, int y, int w, float time, Color color, float alpha = 1.0f);

} // namespace icon
