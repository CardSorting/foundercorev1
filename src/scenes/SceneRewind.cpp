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
    civ::drawBackdrop(sceneTime, alpha, 1);
    civ::drawEditorialFrame({"2022-2015", "REWIND", "THE PRESENT HAS A PAST.",
                             "TIMELINE ENGINE", "SCRUB BACKWARD", "DENSITY COLLAPSE",
                             palette::CapitalGold, 1, 1},
                            story, sceneTime, alpha);

    const float scrub = motion::smoothstep(0.0f, 2.4f, sceneTime);
    civ::drawRewindSpine(sceneTime, alpha);

    const Rectangle ghost = {48, 112, 174, 66};
    icon::drawChatWindow(ghost, "What changed tech?", 18,
                         motion::pulse(sceneTime, 1.5f),
                         alpha * (1.0f - scrub) * 0.46f);

    for (int i = 0; i < 9; ++i) {
        const int y = layout::CENTER_Y + 22 + i * 28;
        const float t = motion::loop(sceneTime * 1.7f + i * 0.11f, 1.0f);
        const int offset = px::snap((0.5f - t) * 86.0f);
        DrawRectangle(22 + offset, y, 226, 2,
                      palette::WithAlpha(i % 2 ? palette::AlertRed : palette::ResearchBlue,
                                         alpha * (1.0f - scrub * 0.45f) * 0.12f));
    }

    if (beats_.passed("history_lock", sceneTime)) {
        const float lock = motion::smoothstep(2.2f, 3.0f, sceneTime);
        DrawRectangle(layout::CX - 46, layout::FOCAL_Y + 82, 92, 18,
                      palette::WithAlpha(palette::ArchiveGraphite, 0.9f * alpha * lock));
        DrawRectangleLines(layout::CX - 46, layout::FOCAL_Y + 82, 92, 18,
                           palette::WithAlpha(palette::InstOpenAI, alpha * lock));
        DrawText("2015 LOCKED", layout::CX - 34, layout::FOCAL_Y + 88, 6,
                 palette::WithAlpha(palette::ArchiveText, alpha * lock));
    }

    if (beats_.passed("silence_frame", sceneTime)) {
        const float quiet = motion::smoothstep(3.1f, 3.55f, sceneTime);
        DrawRectangle(0, layout::CENTER_Y, px::VW, layout::CENTER_H,
                      palette::WithAlpha(BLACK, 0.28f * quiet * alpha));
        DrawText("BEFORE THE RACE", layout::CX - 44, layout::FOCAL_Y - 4, 7,
                 palette::WithAlpha(palette::ArchiveText, quiet * alpha));
    }

    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
