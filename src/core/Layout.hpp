#pragma once
// Portrait 9:16 composition anchors — phone-first vertical storytelling.

#include "render/PixelCanvas.hpp"
#include "systems/Timeline.hpp"

namespace layout {

constexpr int CX = px::VW / 2;       // 135
constexpr int SAFE_L = 18;
constexpr int SAFE_R = px::VW - 18;

// 0-14%: editorial strike zone.
constexpr int TOP_Y = 0;
constexpr int TOP_H = 67;
constexpr int HEADER_Y = 7;
constexpr int CAPTION_Y = 48;

// 14-74%: dominant historical action. Keep the center band privileged.
constexpr int CENTER_Y = 67;
constexpr int CENTER_H = 288;
constexpr int CENTER_TOP = CENTER_Y + 10;
constexpr int FOCAL_Y = 214;
constexpr int CENTER_BOTTOM = CENTER_Y + CENTER_H;

// 74-90%: Bloomberg-style context field. 90-100% stays platform-safe.
constexpr int CONTEXT_Y = 355;
constexpr int CONTEXT_H = 77;
constexpr int SAFE_Y = 432;
constexpr int SAFE_H = px::VH - SAFE_Y;
constexpr int HORIZON_Y = 354;
constexpr int TIMELINE_Y = 417;
constexpr int TIMELINE_X = 18;
constexpr int TIMELINE_W = 234;

constexpr int CENTER_BAND_L = 54;
constexpr int CENTER_BAND_R = 216;

inline Timeline makeTimeline() { return Timeline(TIMELINE_X, TIMELINE_Y, TIMELINE_W); }

inline Vector2 towerBase(int index) {
    const Vector2 p[] = {{86, 326}, {184, 326}, {104, 348}, {166, 348}};
    return p[index % 4];
}

inline Vector2 towerStack(int index) {
    const Vector2 p[] = {{CX, 330}, {86, 348}, {184, 348}, {CX, 352}};
    return p[index % 4];
}

inline Vector2 focal() { return {static_cast<float>(CX), static_cast<float>(FOCAL_Y)}; }
inline Vector2 topCloud() { return {static_cast<float>(CX), 130.0f}; }
inline Vector2 bottomNode() { return {static_cast<float>(CX), 292.0f}; }

} // namespace layout
