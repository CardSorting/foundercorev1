#include "scenes/SceneMicrosoftPartnership.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/CivilizationOS.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"

SceneMicrosoftPartnership::SceneMicrosoftPartnership()
    : microsoft_({layout::CX(), 132}, 15, palette::InstMicrosoft, "MSFT", NodeImportance::Institution)
    , openAI_({layout::CX(), 304}, 13, palette::InstOpenAI, "OPENAI", NodeImportance::Major)
    , pipeline_({layout::CX(), 150}, {layout::CX(), 286}, palette::CloudViolet, EdgeKind::Partnership)
    , timeline_(layout::makeTimeline()) {
    openAI_.setEvolution(icon::OpenAIEvolution::Compute);
}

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
                                     const StoryState& story) {
    civ::drawBackdrop(sceneTime, alpha, 3, palette::CloudViolet);
    civ::drawCenterReticle(sceneTime, palette::CloudViolet, alpha);
    civ::drawImpactFlash(sceneTime, 1.5f, palette::CloudViolet, alpha);

    if (beats_.passed("cloud_enter", sceneTime)) {
        icon::drawCloudNode({layout::CX() - 34.0f, 104}, 22, palette::CloudViolet, sceneTime, alpha * 0.7f);
        icon::drawCloudNode({layout::CX() + 34.0f, 100}, 24, palette::CloudViolet, sceneTime, alpha * 0.7f);
        for (int i = 0; i < 5; ++i) {
            const float y = 164.0f + i * 24.0f + motion::pulse(sceneTime + i, 1.0f) * 4.0f;
            DrawRectangle(layout::CX() - 4, px::snap(y), 8, 12,
                          palette::WithAlpha(palette::CloudViolet, alpha * 0.28f));
        }
    }

    pipeline_.setAlpha(alpha);
    pipeline_.draw(sceneTime);
    microsoft_.setAlpha(alpha);
    openAI_.setAlpha(alpha);
    microsoft_.draw(sceneTime);
    openAI_.draw(sceneTime);
    DrawText("AZURE SCALE", layout::CX() - 34, 216, 6,
             palette::WithAlpha(palette::ArchiveText,
                                alpha * motion::smoothstep(1.5f, 2.6f, sceneTime)));
    icon::drawMachineLabel(layout::CX() - 66, 238, "CLOUD DESCENT", palette::CloudViolet,
                           alpha * motion::smoothstep(0.8f, 1.7f, sceneTime));
    icon::drawMachineLabel(layout::CX() + 20, 238, "CAPACITY ROUTE", palette::CloudViolet,
                           alpha * motion::smoothstep(1.8f, 2.8f, sceneTime));
    civ::drawAdoptionCounter(76, 252, 118, story.computeIntensity, palette::CloudViolet,
                             sceneTime, alpha * motion::smoothstep(2.0f, 3.4f, sceneTime));

    civ::drawEditorialFrame({"2019", "MICROSOFT ALLIANCE.", "THE SCALE SHIFTED.",
                             "FLOW ENGINE", "CLOUD PIPELINE / CAPITAL",
                             "PARTNERSHIP STABILIZES SCALE", palette::CloudViolet, 6, 3},
                            story, sceneTime, alpha);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
