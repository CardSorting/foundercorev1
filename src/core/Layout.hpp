#pragma once
// Portrait 9:16 composition anchors — phone-first vertical storytelling.

#include "render/PixelCanvas.hpp"
#include "systems/Timeline.hpp"

namespace layout {

constexpr int CX = px::VW / 2;       // 135
constexpr int SAFE_L = 18;
constexpr int SAFE_R = px::VW - 18;

// 0-22%: headline / year / emotional framing.
constexpr int TOP_Y = 0;
constexpr int TOP_H = 106;
constexpr int HEADER_Y = 20;
constexpr int CAPTION_Y = 46;

// 22-72%: dominant visual story object. Keep the center band privileged.
constexpr int CENTER_Y = 106;
constexpr int CENTER_H = 240;
constexpr int CENTER_TOP = CENTER_Y + 10;
constexpr int FOCAL_Y = 228;
constexpr int CENTER_BOTTOM = CENTER_Y + CENTER_H;

// 72-100%: context systems, subtitles, labels, timeline, platform-safe UI.
constexpr int CONTEXT_Y = 346;
constexpr int CONTEXT_H = px::VH - CONTEXT_Y;
constexpr int HORIZON_Y = 382;
constexpr int TIMELINE_Y = 452;
constexpr int TIMELINE_X = 18;
constexpr int TIMELINE_W = 234;

constexpr int CENTER_BAND_L = 54;
constexpr int CENTER_BAND_R = 216;

inline Timeline makeTimeline() { return Timeline(TIMELINE_X, TIMELINE_Y, TIMELINE_W); }

inline Vector2 towerBase(int index) {
    const Vector2 p[] = {{86, 326}, {184, 326}, {104, 394}, {166, 394}};
    return p[index % 4];
}

inline Vector2 towerStack(int index) {
    const Vector2 p[] = {{CX, 330}, {86, 360}, {184, 360}, {CX, 420}};
    return p[index % 4];
}

inline Vector2 focal() { return {static_cast<float>(CX), static_cast<float>(FOCAL_Y)}; }
inline Vector2 topCloud() { return {static_cast<float>(CX), 130.0f}; }
inline Vector2 bottomNode() { return {static_cast<float>(CX), 292.0f}; }

} // namespace layout
