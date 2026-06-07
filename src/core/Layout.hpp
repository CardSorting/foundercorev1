#pragma once
// 4:3 Arcade-Documentary composition anchors.
// Institutional, deliberate, museum-grade framing.

#include "render/PixelCanvas.hpp"
#include "systems/Timeline.hpp"

namespace layout {

inline int CX() { return px::VW / 2; }
inline int CY() { return px::VH / 2; }
inline int SAFE_L() { return 12; }
inline int SAFE_R() { return px::VW - 12; }

// TOP BAND (0–15%): Headline + year.
inline int TOP_Y() { return 0; }
inline int TOP_H() { return static_cast<int>(px::VH * 0.15f); }
inline int HEADER_Y() { return 8; }
inline int YEAR_Y() { return 24; }

// CENTER FIELD (15–78%): Primary story object.
inline int CENTER_Y() { return TOP_H(); }
inline int CENTER_TOP() { return CENTER_Y(); }
inline int CENTER_H() { return static_cast<int>(px::VH * 0.63f); }
inline int FOCAL_Y() { return CENTER_Y() + static_cast<int>(CENTER_H() * 0.5f); }
inline int CENTER_BOTTOM() { return CENTER_Y() + CENTER_H(); }
inline int HORIZON_Y() { return CENTER_BOTTOM(); }
inline int CENTER_BAND_L() { return SAFE_L(); }
inline int CENTER_BAND_R() { return SAFE_R(); }

// LOWER BAND (78–100%): Timeline + metadata + supporting systems.
inline int LOWER_Y() { return CENTER_BOTTOM(); }
inline int LOWER_H() { return px::VH - LOWER_Y(); }
inline int TIMELINE_Y() { return px::VH - 16; }
inline int TIMELINE_X() { return 12; }
inline int TIMELINE_W() { return px::VW - 24; }

inline Timeline makeTimeline() { return Timeline(TIMELINE_X(), TIMELINE_Y(), TIMELINE_W()); }

// Institutional anchors for story objects
inline Vector2 focal() { return {static_cast<float>(CX()), static_cast<float>(FOCAL_Y())}; }
inline Vector2 topCenter() { return {static_cast<float>(CX()), static_cast<float>(CENTER_Y() + 20)}; }
inline Vector2 bottomCenter() { return {static_cast<float>(CX()), static_cast<float>(CENTER_BOTTOM() - 20)}; }

// Grid system for institutional layouts
inline int gridX(int col) { return col * (px::VW / 12); }
inline int gridY(int row) { return row * (px::VH / 12); }

} // namespace layout
