#pragma once
// Museum placards, terminal captions, institutional nameplates.

#include "raylib.h"

namespace placard {

void drawMuseumPlacard(int x, int y, const char* yearTag, const char* headline, float alpha = 1.0f);

void drawTerminalCaption(int x, int y, const char* text, float blinkPhase, float alpha = 1.0f);

void drawNameplate(Vector2 anchor, const char* name, Color accent, float alpha = 1.0f);

void drawSceneHeader(int y, const char* tag, const char* title, float alpha = 1.0f);

} // namespace placard
