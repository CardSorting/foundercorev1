#pragma once
// Arcade documentary transition language.

enum class TransitionKind {
    Crossfade,
    RewindSmash,     // 2022 chaos → scrub to 2015
    TimelineWhip,    // horizontal year pull
    DataWipe,        // packet sweep rebuild
    NodeZoom,        // push into node
    AlertInterrupt,  // red flash cut
    TerminalBoot     // boot sequence reveal
};

namespace transition {

TransitionKind kindForExit(int sceneIndex);

void drawOverlay(TransitionKind kind, float t, float alpha);

} // namespace transition
