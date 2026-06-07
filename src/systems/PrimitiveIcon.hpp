#pragma once
// Pixel-perfect primitive icons — procedural sprite-like shapes from rectangles/lines.

#include "raylib.h"

namespace icon {

void drawInstitutionTower(Vector2 base, int width, int height, Color body, Color accent,
                          float time, float labPulse, float alpha = 1.0f);

void drawFounderBust(Vector2 pos, Color color, float alpha = 1.0f);

void drawPaperIcon(Vector2 pos, float alpha = 1.0f);

void drawGpuBlock(Vector2 pos, int w, int h, Color color, float time, float heat = 0.0f,
                  float alpha = 1.0f);

void drawCloudNode(Vector2 pos, int size, Color color, float time, float alpha = 1.0f);

void drawChatWindow(Rectangle bounds, const char* prompt, int charsVisible,
                    float cursorBlink, float alpha = 1.0f);

void drawInvestorNode(Vector2 pos, float alpha, float time);

void drawAlertPanel(Vector2 pos, int w, int h, float flash, float alpha = 1.0f);

void drawTimelineTick(Vector2 pos, bool active, float time);

void drawLoadingRing(Vector2 center, float radius, float progress, Color color, float alpha = 1.0f);

void drawShockwave(Vector2 center, float radius, Color color, float alpha);

void drawDataCenterRack(Vector2 pos, int w, int h, float time, float alpha = 1.0f);

void drawDoctrineCard(Vector2 pos, const char* label, Color accent, float alpha = 1.0f);

void drawUserDot(Vector2 pos, Color color, float alpha);

void drawPipelineSegment(Vector2 from, Vector2 to, Color color, float segmentPhase, float alpha);

void drawGridBackground(float time, float alpha = 1.0f);

void drawHorizonLine(int y, Color color, float alpha = 1.0f);

void drawMapContour(float time, float alpha = 1.0f);

} // namespace icon
