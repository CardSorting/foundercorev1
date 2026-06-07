#include "scenes/SceneMicrosoftPartnership.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"

SceneMicrosoftPartnership::SceneMicrosoftPartnership()
    : microsoft_({60, layout::FOCAL_Y}, 14, palette::InstMicrosoft, "MSFT", NodeImportance::Institution)
    , openAI_({210, layout::FOCAL_Y}, 12, palette::InstOpenAI, "OPENAI", NodeImportance::Major)
    , pipeline_({60, layout::FOCAL_Y}, {210, layout::FOCAL_Y}, palette::CloudViolet, EdgeKind::Partnership)
    , timeline_(layout::makeTimeline()) {}

void SceneMicrosoftPartnership::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("cloud_enter", 0.5f);
    beats_.beat("pipeline_on", 1.5f);
    beats_.beat("stabilize", 4.5f);
    beats_.reset();
    pipeline_.setDrawProgress(0.0f);
    timeline_.addEvent(2019, "PARTNERSHIP", palette::CloudViolet);
    timeline_.setActiveYear(2019);
}

void SceneMicrosoftPartnership::update(float dt, float sceneTime, CameraRig& /*camera*/,
                                       StoryState& story, CompositionGuard& /*guard*/) {
    pipeline_.setDrawProgress(motion::delayedLerp(0.0f, 1.0f, sceneTime, 1.5f, 2.5f));
    if (beats_.passed("stabilize", sceneTime)) {
        openAI_.setRadius(12.0f + motion::pulse(sceneTime, 0.4f) * 2.0f);
    }
    pipeline_.setFrom(microsoft_.position());
    pipeline_.setTo(openAI_.position());
    microsoft_.update(dt, sceneTime);
    openAI_.update(dt, sceneTime);
    pipeline_.update(dt, sceneTime);
    story.lerpToward(dt, 0.2f, 0.15f, 0.4f, 0.6f);
    timeline_.update(dt, sceneTime);
}

void SceneMicrosoftPartnership::draw(float sceneTime, float alpha, CameraRig& /*camera*/,
                                     const StoryState& /*story*/) {
    icon::drawGridBackground(sceneTime, alpha);

    DrawText("2019: MICROSOFT", layout::CX - 42, layout::CAPTION_Y, 6,
             palette::WithAlpha(palette::CloudViolet, alpha));
    DrawText("ENTERS.", layout::CX - 20, layout::CAPTION_Y + 10, 6,
             palette::WithAlpha(palette::ArchiveText, alpha));

    if (beats_.passed("cloud_enter", sceneTime)) {
        icon::drawCloudNode({60, 100}, 22, palette::CloudViolet, sceneTime, alpha);
        icon::drawCloudNode({210, 95}, 24, palette::CloudViolet, sceneTime, alpha);
    }

    pipeline_.setAlpha(alpha);
    pipeline_.draw(sceneTime);
    microsoft_.setAlpha(alpha);
    openAI_.setAlpha(alpha);
    microsoft_.draw(sceneTime);
    openAI_.draw(sceneTime);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
