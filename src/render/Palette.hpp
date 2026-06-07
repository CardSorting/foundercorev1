#pragma once
// Named palette — "tech history museum terminal" identity.
// Reusable across future episodes (NVIDIA, Stripe, YC, etc.).

#include "raylib.h"
#include <algorithm>
#include <cmath>

namespace palette {

// ArchiveDark — backgrounds, grid, muted text
inline constexpr Color ArchiveDark      = {14, 18, 28, 255};
inline constexpr Color ArchiveGraphite    = {22, 28, 40, 255};
inline constexpr Color ArchiveGrid        = {32, 42, 58, 100};
inline constexpr Color ArchiveMuted       = {90, 102, 128, 255};
inline constexpr Color ArchiveText        = {210, 218, 232, 255};

// ResearchBlue — OpenAI / lab / research
inline constexpr Color ResearchBlue       = {72, 148, 220, 255};
inline constexpr Color ResearchBlueDim    = {48, 96, 148, 255};
inline constexpr Color ResearchBlueGlow   = {120, 180, 240, 120};

// CapitalGold — investor / funding flows
inline constexpr Color CapitalGold        = {220, 176, 64, 255};
inline constexpr Color CapitalGoldDim     = {160, 128, 48, 255};

// AlertRed — panic / competitive pressure
inline constexpr Color AlertRed           = {220, 64, 72, 255};
inline constexpr Color AlertRedDim        = {140, 40, 48, 255};
inline constexpr Color AlertYellow          = {232, 192, 64, 255};

// ComputeGreen — terminal / systems / infrastructure
inline constexpr Color ComputeGreen       = {64, 180, 120, 255};
inline constexpr Color ComputeGreenDim    = {40, 120, 80, 255};
inline constexpr Color TerminalGreen        = {80, 200, 120, 255};

// CloudViolet — cloud partnership / scale
inline constexpr Color CloudViolet          = {120, 96, 200, 255};
inline constexpr Color CloudVioletDim       = {80, 64, 140, 255};

// NeutralPaper — documents / historical records
inline constexpr Color NeutralPaper         = {220, 216, 200, 255};
inline constexpr Color NeutralPaperBar      = {72, 120, 180, 255};

// Institutional accents (symbolic, not literal logos)
inline constexpr Color InstGoogle           = {220, 80, 64, 255};
inline constexpr Color InstMeta               = {64, 120, 220, 255};
inline constexpr Color InstMicrosoft          = {96, 168, 64, 255};
inline constexpr Color InstAmazon             = {220, 152, 48, 255};
inline constexpr Color InstNvidia             = {96, 180, 48, 255};
inline constexpr Color InstAnthropic          = {200, 168, 128, 255};
inline constexpr Color InstDeepMind           = {140, 96, 220, 255};
inline constexpr Color InstOpenAI             = ResearchBlue;
inline constexpr Color EdgeFlow               = ResearchBlueDim;
inline constexpr Color GPUPurple              = {120, 88, 200, 255};

inline Color WithAlpha(Color c, float a) {
    c.a = static_cast<unsigned char>(std::clamp(a, 0.0f, 1.0f) * 255.0f);
    return c;
}

inline Color Lerp(Color a, Color b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return {
        static_cast<unsigned char>(a.r + (b.r - a.r) * t),
        static_cast<unsigned char>(a.g + (b.g - a.g) * t),
        static_cast<unsigned char>(a.b + (b.b - a.b) * t),
        static_cast<unsigned char>(a.a + (b.a - a.a) * t)
    };
}

// Pulse color toward brighter variant — arcade attract-mode idle
inline Color PulseColor(Color base, Color bright, float phase) {
    const float p = 0.5f + 0.5f * std::sin(phase * 6.2831853f);
    return Lerp(base, bright, p * 0.35f);
}

// Scene-specific palette presets
struct ScenePalette {
    Color background;
    Color accent;
    Color secondary;
};

inline ScenePalette ForScene(int index) {
    switch (index) {
        case 0: return {ArchiveDark, AlertRed, CapitalGold};                // ChatGPT panic
        case 1: return {ArchiveDark, CapitalGold, ArchiveMuted};            // Rewind
        case 2: return {ArchiveDark, ResearchBlueDim, ArchiveMuted};        // 2015 vaults
        case 3: return {ArchiveDark, InstOpenAI, ResearchBlueGlow};         // OpenAI forms
        case 4: return {ArchiveDark, ResearchBlue, NeutralPaper};           // Mission
        case 5: return {ArchiveGraphite, ComputeGreen, GPUPurple};          // Compute
        case 6: return {ArchiveDark, CloudViolet, InstMicrosoft};           // Microsoft
        case 7: return {ArchiveDark, ArchiveText, InstOpenAI};              // ChatGPT
        case 8: return {ArchiveGraphite, AlertRed, CapitalGold};            // Industry
        case 9: return {ArchiveDark, ResearchBlue, InstNvidia};             // AI race
        default: return {ArchiveDark, ResearchBlue, ArchiveMuted};
    }
}

} // namespace palette
