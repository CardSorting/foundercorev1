#include "scenes/SceneIndustryReacts.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/CivilizationOS.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"

SceneIndustryReacts::SceneIndustryReacts() : timeline_(layout::makeTimeline()) {}

void SceneIndustryReacts::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("alert_sweep", 0.3f);
    beats_.beat("startup_spawn", 1.0f);
    beats_.beat("capital_flood", 2.5f);
    beats_.reset();

    towers_ = {
        {{(float)layout::CX(), 143}, 34, 52, palette::InstGoogle, palette::AlertRed, "GOOGLE"},
        {{97, 165}, 28, 41, palette::InstMeta, palette::AlertYellow, "META"},
        {{223, 165}, 28, 41, palette::InstMicrosoft, palette::AlertRed, "MSFT"},
        {{(float)layout::CX(), 175}, 32, 36, palette::InstAmazon, palette::AlertYellow, "AMZN"},
    };

    startups_.clear();
    for (int row = 0; row < 4; ++row) {
        for (int i = 0; i < 3; ++i) {
            Vector2 pos = {(float)layout::CX() + (i - 1) * 42.0f, 173.0f - row * 14.0f};
            startups_.emplace_back(pos, 4, palette::InstOpenAI, "AI", NodeImportance::Minor);
            startups_.back().setDrawProgress(0.0f);
        }
    }

    capitalLines_.clear();
    for (size_t i = 0; i < startups_.size(); ++i) {
        const float x = (i % 2 == 0) ? 33.0f : 287.0f;
        capitalLines_.emplace_back(Vector2{x, 56.0f + static_cast<float>(i % 4) * 9.0f}, startups_[i].position(),
                                   palette::CapitalGold, EdgeKind::Capital);
        capitalLines_.back().setDrawProgress(0.0f);
    }
    timeline_.setActiveYear(2023);
}

void SceneIndustryReacts::update(float dt, float sceneTime, CameraRig& /*camera*/,
                                 StoryState& story, CompositionGuard& /*guard*/) {
    if (beats_.passed("startup_spawn", sceneTime)) {
        for (size_t i = 0; i < startups_.size(); ++i) {
            const float a = motion::delayedLerp(0.0f, 1.0f, sceneTime, 1.0f + (i / 3) * 0.4f, 0.35f);
            startups_[i].setDrawProgress(a);
            startups_[i].setAlpha(a);
            startups_[i].update(dt, sceneTime);
        }
    }
    if (beats_.passed("capital_flood", sceneTime)) {
        for (size_t i = 0; i < capitalLines_.size(); ++i) {
            capitalLines_[i].setTo(startups_[i].position());
            capitalLines_[i].setDrawProgress(motion::smoothstep(2.5f, 5.0f, sceneTime));
            capitalLines_[i].update(dt, sceneTime);
        }
    }
    story.lerpToward(dt, 0.95f, 0.8f, 0.98f, 0.55f, 6.0f);
    timeline_.update(dt, sceneTime);
}

void SceneIndustryReacts::draw(float sceneTime, float alpha, CameraRig& /*camera*/,
                               const StoryState& story) {
    civ::drawBackdrop(sceneTime, alpha, 5, palette::AlertRed);
    civ::drawSignalRain(18, layout::CENTER_Y() + 8, 284, layout::CENTER_H() - 16, 46,
                        palette::AlertRed, sceneTime, alpha * story.tensionLevel);
    civ::drawCenterReticle(sceneTime, palette::AlertRed, alpha);
    civ::drawImpactFlash(sceneTime, 0.3f, palette::AlertRed, alpha);
    civ::drawImpactFlash(sceneTime, 2.5f, palette::CapitalGold, alpha);

    if (beats_.passed("alert_sweep", sceneTime)) {
        for (int i = 0; i < 5; ++i) {
            const float drop = motion::loop(sceneTime * 0.7f + i * 0.16f, 1.0f);
            DrawRectangle(26 + i * 56, px::snap(38.0f + drop * 63.0f), 28, 10,
                          palette::WithAlpha(palette::AlertRed, alpha * 0.18f * story.tensionLevel));
        }
    }

    for (const auto& t : towers_) {
        const float flash = motion::pulse(sceneTime, 2.5f);
        icon::drawInstitutionTowerEx(t.base, t.width, t.height, t.body, t.accent, t.name,
                                     sceneTime, flash, alpha);
        icon::drawAlertPanel({t.base.x - 8, t.base.y - t.height - 12}, 14, 8, flash, alpha);
    }

    for (auto& cl : capitalLines_) { cl.setAlpha(alpha * story.capitalIntensity); cl.draw(sceneTime); }
    for (auto& s : startups_) { s.setAlpha(s.alpha() * alpha); s.draw(sceneTime); }

    DrawText("STARTUP PROLIFERATION", layout::CX() - 61, 55, 6,
             palette::WithAlpha(palette::CapitalGold,
                                alpha * motion::smoothstep(1.0f, 2.0f, sceneTime)));
    civ::drawAdoptionCounter(48, 125, 224, story.capitalIntensity, palette::CapitalGold,
                             sceneTime, alpha * motion::smoothstep(2.5f, 3.5f, sceneTime));

    civ::drawEditorialFrame({"2023", "EVERYONE PIVOTED.", "THE ECOSYSTEM REACTED.",
                             "VISUAL TENSION", "ALERTS / CAPITAL / STARTUPS",
                             "CONTROLLED CHAOS", palette::AlertRed, 8, 5},
                            story, sceneTime, alpha);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
