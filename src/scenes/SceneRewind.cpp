#include "scenes/SceneRewind.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include "systems/CivilizationOS.hpp"
#include "systems/PrimitiveIcon.hpp"

#include <cstdio>

SceneRewind::SceneRewind() : timeline_(layout::makeTimeline()) {}

void SceneRewind::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("scrub_start", 0.0f);
    beats_.beat("history_lock", 2.2f);
    beats_.beat("silence_frame", 3.1f);
    beats_.reset();

    timeline_.addEvent(2015, "FOUNDING", palette::InstOpenAI);
    timeline_.addEvent(2022, "CHATGPT", palette::ArchiveText);
    timeline_.setActiveYear(2022);
}

void SceneRewind::update(float dt, float sceneTime, CameraRig& camera,
                         StoryState& story, CompositionGuard& /*guard*/) {
    const float rewind = motion::smoothstep(0.0f, 2.4f, sceneTime);
    const int year = 2022 - static_cast<int>(rewind * 7.0f);
    story.setEra(year);
    story.lerpToward(dt, 0.18f, 0.12f, 0.08f, 0.12f, 7.0f);
    camera.setTargetZoom(1.0f - 0.08f * motion::pulse(sceneTime, 0.6f) * (1.0f - rewind));
    timeline_.setActiveYear(rewind > 0.72f ? 2015 : 2022);
    timeline_.update(dt, sceneTime);
}
void SceneRewind::draw(float sceneTime, float alpha, CameraRig& /*camera*/,
                       const StoryState& story) {
    civ::drawBackdrop(sceneTime, alpha, 1, palette::CapitalGold);
    civ::drawEditorialFrame({"2022-2015", "REWIND", "THE PRESENT HAS A PAST.",
                             "TIMELINE ENGINE", "SCRUB BACKWARD", "DENSITY COLLAPSE",
                             palette::CapitalGold, 1, 1},
                            story, sceneTime, alpha);

    const float scrub = motion::smoothstep(0.0f, 2.4f, sceneTime);
    
    // REWINDING SCANLINES (Aggressive upward movement)
    for (int i = 0; i < 6; i++) {
        const float scanY = motion::loop(-sceneTime * 2.0f + i * 0.16f, 1.0f) * px::VH;
        DrawRectangle(0, static_cast<int>(scanY), px::VW, 2, palette::WithAlpha(palette::CapitalGold, 0.12f * alpha * (1.0f - scrub)));
    }

    civ::drawRewindSpine(sceneTime, alpha);
    icon::drawCRTRollback(sceneTime, scrub, alpha);

    const Rectangle ghost = {layout::CX() - 80, 80, 160, 50};
    icon::drawChatWindow(ghost, "What changed tech?", 18,
                         motion::pulse(sceneTime, 1.5f), sceneTime,
                         alpha * (1.0f - scrub) * 0.46f);
    
    // REVERSE PACKET ROUTING (Diverging from center)
    for (int i = 0; i < 12; i++) {
        const float t = motion::loop(-sceneTime * 1.5f + i * 0.08f, 1.0f);
        const float ang = i * 0.523f;
        const float r = t * 110.0f;
        DrawRectangle(layout::CX() + static_cast<int>(std::cos(ang) * r), 
                      layout::FOCAL_Y() + static_cast<int>(std::sin(ang) * r), 
                      2, 2, palette::WithAlpha(palette::AlertRed, alpha * (1.0f - scrub) * (1.0f - t)));
    }

    if (beats_.passed("history_lock", sceneTime)) {
        const float lock = motion::smoothstep(2.2f, 3.0f, sceneTime);
        DrawRectangle(layout::CX() - 46, layout::FOCAL_Y() + 50, 92, 18,
                      palette::WithAlpha(palette::ArchiveGraphite, 0.9f * alpha * lock));
        DrawRectangleLines(layout::CX() - 46, layout::FOCAL_Y() + 50, 92, 18,
                           palette::WithAlpha(palette::InstOpenAI, alpha * lock));
        DrawText("2015 LOCKED", layout::CX() - 34, layout::FOCAL_Y() + 56, 6,
                 palette::WithAlpha(palette::ArchiveText, alpha * lock));
    }

    if (beats_.passed("silence_frame", sceneTime)) {
        const float quiet = motion::smoothstep(3.1f, 3.55f, sceneTime);
        DrawRectangle(0, layout::CENTER_Y(), px::VW, layout::CENTER_H(),
                      palette::WithAlpha(BLACK, 0.28f * quiet * alpha));
        DrawText("BEFORE THE RACE", layout::CX() - 44, layout::FOCAL_Y() - 4, 7,
                 palette::WithAlpha(palette::ArchiveText, quiet * alpha));
    }

    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
