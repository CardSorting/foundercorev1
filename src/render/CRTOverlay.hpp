#pragma once
// Subtle CRT scanline layer — museum terminal artifact, not cyberpunk clutter.

#include "raylib.h"

class CRTOverlay {
public:
    void draw(int screenW, int screenH, float time) const;
};
