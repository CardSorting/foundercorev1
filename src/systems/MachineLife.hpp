#pragma once
// Continuous machine-life — infrastructure hum, packet traffic, diagnostic flicker.
// Micro detail intensifies when the timeline is paused.

#include "raylib.h"

namespace life {

void drawAmbient(float time, float alpha, int density = 3);
void drawContextDiagnostics(float time, bool paused, Color accent, float alpha);
void drawMarginPackets(float time, float alpha);
void drawScanlineDrift(float time, float alpha);
void drawInfrastructureBreath(float time, float alpha);

} // namespace life
