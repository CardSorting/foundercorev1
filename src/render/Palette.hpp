#pragma once
// Named palette — "tech history museum terminal" identity.
// Reusable across future episodes (NVIDIA, Stripe, YC, etc.).

#include "raylib.h"
#include <algorithm>
#include <cmath>

namespace palette {

// ArchiveDark — backgrounds, grid, muted text
inline constexpr Color ArchiveDark      = {10, 12, 18, 255};
inline constexpr Color ArchiveGraphite    = {18, 22, 32, 255};
inline constexpr Color ArchiveGrid        = {28, 36, 50, 120};
inline constexpr Color ArchiveMuted       = {75, 88, 115, 255};
inline constexpr Color ArchiveText        = {220, 228, 240, 255};

// ResearchBlue — OpenAI / lab / research (Academic Optimism)
inline constexpr Color ResearchBlue       = {50, 140, 255, 255};
inline constexpr Color ResearchBlueDim    = {25, 70, 140, 255};
inline constexpr Color ResearchBlueGlow   = {120, 190, 255, 140};

// CapitalGold — investor / funding flows (Investment Pressure)
inline constexpr Color CapitalGold        = {255, 190, 30, 255};
inline constexpr Color CapitalGoldDim     = {160, 110, 10, 255};

// AlertRed — panic / competitive pressure (Industry Escalation)
inline constexpr Color AlertRed           = {255, 40, 60, 255};
inline constexpr Color AlertRedDim        = {140, 20, 30, 255};
inline constexpr Color AlertYellow          = {255, 220, 0, 255};

// InfrastructureGreen — Compute / Industrial (GPU Gravity)
inline constexpr Color InfrastructureGreen    = {0, 255, 120, 255};
inline constexpr Color InfrastructureGreenDim = {0, 100, 50, 255};
inline constexpr Color ComputeGreen           = InfrastructureGreen;
inline constexpr Color ComputeGreenDim        = InfrastructureGreenDim;
inline constexpr Color TerminalGreen          = {100, 255, 160, 255};

// CloudViolet — cloud partnership / scale (Platform Consolidation)
inline constexpr Color CloudViolet          = {160, 80, 255, 255};
inline constexpr Color CloudVioletDim       = {80, 30, 160, 255};

// NeutralPaper — documents / historical records (Idealism)
inline constexpr Color NeutralPaper         = {235, 230, 210, 255};
inline constexpr Color NeutralPaperBar      = {60, 130, 200, 255};

// Institutional accents (symbolic, not literal logos)
inline constexpr Color InstGoogle           = {234, 67, 53, 255};  // Google Red
inline constexpr Color InstMeta               = {0, 129, 251, 255};  // Meta Blue
inline constexpr Color InstMicrosoft          = {127, 186, 0, 255};  // Microsoft Green
inline constexpr Color InstAmazon             = {255, 153, 0, 255};  // Amazon Orange
inline constexpr Color InstNvidia             = {118, 185, 0, 255};  // Nvidia Green
inline constexpr Color InstAnthropic          = {210, 180, 140, 255}; // Anthropic Tan
inline constexpr Color InstDeepMind           = {130, 70, 230, 255};
inline constexpr Color InstOpenAI             = ResearchBlue;
inline constexpr Color EdgeFlow               = ResearchBlueDim;
inline constexpr Color GPUPurple              = {150, 100, 250, 255};

// Machine Diagnostics / Metadata
inline constexpr Color MetaDataGrey           = {50, 65, 90, 255};
inline constexpr Color SignalWhite            = {255, 255, 255, 255};
inline constexpr Color TerminalWhite          = {244, 248, 255, 255};
inline constexpr Color TerminalWhiteDim       = {188, 196, 214, 255};
inline constexpr Color PhosphorGlow           = {180, 255, 220, 60};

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
