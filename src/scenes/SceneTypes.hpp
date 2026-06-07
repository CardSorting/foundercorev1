#pragma once

#include "raylib.h"

struct TowerInst {
    Vector2 base;
    int width;
    int height;
    Color body;
    Color accent;
    const char* name;
};
