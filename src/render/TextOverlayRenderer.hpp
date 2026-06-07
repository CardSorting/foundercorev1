#pragma once

#include "raylib.h"
#include <string>

class TextOverlayRenderer {
public:
    void drawHeadline(const std::string& text, int x, int y, int fontSize, Color color);
    void drawSubtitle(const std::string& text, int screenW, int screenH);
    void drawStatus(const std::string& text, int x, int y, Color color);
};
