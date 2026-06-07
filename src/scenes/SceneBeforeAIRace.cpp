#include "scenes/SceneBeforeAIRace.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/CivilizationOS.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"

SceneBeforeAIRace::SceneBeforeAIRace() : timeline_(layout::makeTimeline()) {}

void SceneBeforeAIRace::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("tower_1", 0.5f);
    beats_.beat("tower_all", 1.5f);
    beats_.beat("lab_pulse", 3.0f);
    beats_.beat("core_scan", 5.0f);
    beats_.reset();

    towers_ = {
        {{layout::CX(), 340}, 48, 156, palette::InstGoogle, palette::InstGoogle, "GOOGLE"},
        {{78, 350}, 34, 120, palette::InstMeta, palette::InstMeta, "META"},
        {{192, 350}, 34, 124, palette::InstMicrosoft, palette::InstMicrosoft, "MSFT"},
        {{layout::CX(), 354}, 42, 88, palette::InstAmazon, palette::InstAmazon, "AMZN"},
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
                             const StoryState& story) {
    civ::drawBackdrop(sceneTime, alpha, 2, palette::ArchiveMuted);
    icon::drawHorizonLine(layout::HORIZON_Y(), palette::ArchiveMuted, 0.5f * alpha);
    civ::drawCenterReticle(sceneTime, palette::ResearchBlueDim, alpha * 0.7f);

    for (size_t i = 0; i < towers_.size(); ++i) {
        const float t = motion::delayedLerp(0.0f, 1.0f, sceneTime, 0.4f + i * 0.25f, 0.5f);
        const float lab = beats_.passed("lab_pulse", sceneTime) ? motion::pulse(sceneTime, 0.5f) * 0.6f : 0.2f;
        icon::drawInstitutionTowerEx(towers_[i].base, towers_[i].width, towers_[i].height,
                                     towers_[i].body, towers_[i].accent, towers_[i].name,
                                     sceneTime, lab, alpha * t);
        if (t > 0.5f) {
            placard::drawNameplate({towers_[i].base.x, towers_[i].base.y - towers_[i].height - 4},
                                   towers_[i].name, towers_[i].accent, alpha * t * 0.8f);
        }
    }

    if (beats_.passed("core_scan", sceneTime)) {
        const float scan = motion::smoothstep(5.0f, 7.0f, sceneTime);
        DrawRectangle(layout::CENTER_BAND_L(), px::snap(184.0f + scan * 118.0f), 162, 2,
                      palette::WithAlpha(palette::ResearchBlue, 0.55f * alpha));
        DrawText("AI CORES WERE INTERNAL", layout::CX() - 57, 116, 6,
                 palette::WithAlpha(palette::ArchiveMuted, alpha * scan));
    }

    civ::drawEditorialFrame({"2015", "AI LIVED INSIDE GIANTS.", "CENTRALIZED POWER.",
                             "DENSITY ENGINE", "TOWERS / LAB CORES",
                             "PUBLIC ACCESS: NEAR ZERO", palette::ResearchBlueDim, 2, 2},
                            story, sceneTime, alpha);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
