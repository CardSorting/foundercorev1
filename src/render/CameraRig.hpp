#pragma once
// Documentary camera — smooth pan/zoom, integer-snapped output positions.

#include "raylib.h"
#include "render/PixelCanvas.hpp"

class CameraRig {
public:
    void setTargetZoom(float z) { targetZoom_ = z; }
    void setTargetOffset(Vector2 o) { targetOffset_ = o; }
    void snapTo(float zoom, Vector2 offset);

    void update(float dt);

    // Transform virtual-space point through camera (output snapped to pixel grid)
    Vector2 apply(Vector2 p) const;
    float zoom() const { return zoom_; }

private:
    float zoom_ = 1.0f;
    float targetZoom_ = 1.0f;
    Vector2 offset_{0, 0};
    Vector2 targetOffset_{0, 0};
};
