#pragma once
// Portrait 9:16 composition anchors — phone-first vertical storytelling.

#include "render/PixelCanvas.hpp"
#include "systems/Timeline.hpp"

namespace layout {

inline int CX() { return px::VW / 2; }
inline int SAFE_L() { return 18; }
inline int SAFE_R() { return px::VW - 18; }

// 0-14%: editorial strike zone.
inline int TOP_Y() { return 0; }
inline int TOP_H() { return static_cast<int>(px::VH * 0.14f); }
inline int HEADER_Y() { return 7; }
inline int CAPTION_Y() { return static_cast<int>(px::VH * 0.10f); }

// 14-74%: dominant historical action.
inline int CENTER_Y() { return TOP_H(); }
inline int CENTER_H() { return static_cast<int>(px::VH * 0.60f); }
inline int CENTER_TOP() { return CENTER_Y() + 10; }
inline int FOCAL_Y() { return CENTER_Y() + static_cast<int>(CENTER_H() * 0.5f); }
inline int CENTER_BOTTOM() { return CENTER_Y() + CENTER_H(); }

// 74-90%: Bloomberg-style context field.
inline int CONTEXT_Y() { return CENTER_BOTTOM(); }
inline int CONTEXT_H() { return static_cast<int>(px::VH * 0.16f); }
inline int SAFE_Y() { return CONTEXT_Y() + CONTEXT_H(); }
inline int SAFE_H() { return px::VH - SAFE_Y(); }
inline int HORIZON_Y() { return CONTEXT_Y() - 1; }
inline int TIMELINE_Y() { return SAFE_Y() - 15; }
inline int TIMELINE_X() { return 18; }
inline int TIMELINE_W() { return px::VW - 36; }

inline int CENTER_BAND_L() { return static_cast<int>(px::VW * 0.2f); }
inline int CENTER_BAND_R() { return static_cast<int>(px::VW * 0.8f); }

inline Timeline makeTimeline() { return Timeline(TIMELINE_X(), TIMELINE_Y(), TIMELINE_W()); }

inline Vector2 towerBase(int index) {
    const float y = CONTEXT_Y() - 28.0f;
    const Vector2 p[] = {
        {px::VW * 0.32f, y}, {px::VW * 0.68f, y},
        {px::VW * 0.38f, y + 22.0f}, {px::VW * 0.62f, y + 22.0f}
    };
    return p[index % 4];
}

inline Vector2 towerStack(int index) {
    const float y = CONTEXT_Y() - 24.0f;
    const Vector2 p[] = {
        {static_cast<float>(CX()), y}, {px::VW * 0.32f, y + 18.0f},
        {px::VW * 0.68f, y + 18.0f}, {static_cast<float>(CX()), y + 22.0f}
    };
    return p[index % 4];
}

inline Vector2 focal() { return {static_cast<float>(CX()), static_cast<float>(FOCAL_Y())}; }
inline Vector2 topCloud() { return {static_cast<float>(CX()), static_cast<float>(TOP_H() + 63)}; }
inline Vector2 bottomNode() { return {static_cast<float>(CX()), static_cast<float>(CENTER_BOTTOM() - 63)}; }

} // namespace layout
