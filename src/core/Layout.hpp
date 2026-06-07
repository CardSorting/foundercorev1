#pragma once
// Portrait 9:16 composition anchors — one focal point per frame.

#include "render/PixelCanvas.hpp"
#include "systems/Timeline.hpp"

namespace layout {

constexpr int CX = px::VW / 2;       // 135
constexpr int HEADER_Y = 8;
constexpr int CAPTION_Y = 36;
constexpr int FOCAL_Y = 200;         // primary story object
constexpr int HORIZON_Y = 340;
constexpr int TIMELINE_Y = 458;
constexpr int TIMELINE_X = 10;
constexpr int TIMELINE_W = 250;

inline Timeline makeTimeline() { return Timeline(TIMELINE_X, TIMELINE_Y, TIMELINE_W); }

// 2×2 tower grid for portrait
inline Vector2 towerBase(int index) {
    const Vector2 p[] = {{68, HORIZON_Y}, {202, HORIZON_Y}, {68, HORIZON_Y + 48}, {202, HORIZON_Y + 48}};
    return p[index % 4];
}

inline Vector2 focal() { return {static_cast<float>(CX), static_cast<float>(FOCAL_Y)}; }

} // namespace layout
