#pragma once

#include "raylib.h"
#include <vector>
#include <string>

class SpriteMuseum {
public:
    void update();
    void draw(float time);

private:
    int currentCategory_ = 0;
    int currentIndex_ = 0;
    float zoom_ = 2.0f;
};
