#include "scenes/SceneBeforeAIRace.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"

SceneBeforeAIRace::SceneBeforeAIRace() : timeline_(layout::makeTimeline()) {}

void SceneBeforeAIRace::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("title", 0.0f);
    beats_.beat("tower_1", 0.5f);
    beats_.beat("tower_all", 1.5f);
    beats_.beat("lab_pulse", 3.0f);
    beats_.reset();

    towers_ = {
        {layout::towerBase(0), 30, 56, palette::InstGoogle, palette::InstGoogle, "GOOGLE"},
        {layout::towerBase(1), 28, 54, palette::InstMeta, palette::InstMeta, "META"},
        {layout::towerBase(2), 30, 56, palette::InstMicrosoft, palette::InstMicrosoft, "MSFT"},
        {layout::towerBase(3), 28, 54, palette::InstAmazon, palette::InstAmazon, "AMZN"},
    };
    timeline_.setActiveYear(2015);
}

void SceneBeforeAIRace::update(float dt, float sceneTime, CameraRig& /*camera*/,
                               StoryState& story, CompositionGuard& /*guard*/) {
    story.lerpToward(dt, 0.1f, 0.05f, 0.1f, 0.15f);
    beats_.update(sceneTime, nullptr);
    timeline_.update(dt, sceneTime);
}

void SceneBeforeAIRace::draw(float sceneTime, float alpha, CameraRig& /*camera*/,
                             const StoryState& /*story*/) {
    icon::drawGridBackground(sceneTime, alpha);
    icon::drawHorizonLine(layout::HORIZON_Y + 20, palette::ArchiveMuted, 0.5f * alpha);

    DrawText("2015: AI LIVED", layout::CX - 36, layout::CAPTION_Y, 6,
             palette::WithAlpha(palette::ArchiveText, alpha));
    DrawText("INSIDE THE GIANTS.", layout::CX - 48, layout::CAPTION_Y + 10, 6,
             palette::WithAlpha(palette::ResearchBlueDim, alpha));

    for (size_t i = 0; i < towers_.size(); ++i) {
        const float t = motion::delayedLerp(0.0f, 1.0f, sceneTime, 0.4f + i * 0.25f, 0.5f);
        const float lab = beats_.passed("lab_pulse", sceneTime) ? motion::pulse(sceneTime, 0.5f) * 0.6f : 0.2f;
        icon::drawInstitutionTower(towers_[i].base, towers_[i].width, towers_[i].height,
                                   towers_[i].body, towers_[i].accent, sceneTime, lab, alpha * t);
        if (t > 0.5f) {
            placard::drawNameplate({towers_[i].base.x, towers_[i].base.y - towers_[i].height - 4},
                                   towers_[i].name, towers_[i].accent, alpha * t * 0.8f);
        }
    }

    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
