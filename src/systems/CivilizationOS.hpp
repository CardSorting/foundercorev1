#pragma once

#include "raylib.h"
#include "core/StoryState.hpp"

namespace civ {

struct EditorialCue {
    const char* year = nullptr;
    const char* headline = nullptr;
    const char* emotion = nullptr;
    const char* systemTag = nullptr;
    const char* footerLeft = nullptr;
    const char* footerRight = nullptr;
    Color accent = WHITE;
    int sceneNumber = 0;
    int density = 2;
};

float payoffPulse(float sceneTime, float interval = 1.25f);
float impactAfter(float sceneTime, float trigger, float duration = 0.22f);

void drawBackdrop(float sceneTime, float alpha, int density);
void drawEditorialFrame(const EditorialCue& cue, const StoryState& story,
                        float sceneTime, float alpha);
void drawCenterReticle(float sceneTime, Color accent, float alpha);
void drawSignalRain(int x, int y, int w, int h, int count, Color color,
                    float sceneTime, float alpha);
void drawMicroLedger(int x, int y, const char* label, const char* value,
                     Color accent, float alpha);
void drawAdoptionCounter(int x, int y, int w, float level, Color accent,
                         float sceneTime, float alpha);
void drawImpactFlash(float sceneTime, float trigger, Color color, float alpha);
void drawContextDiagnostics(float time, bool paused, Color accent, float alpha);

} // namespace civ
