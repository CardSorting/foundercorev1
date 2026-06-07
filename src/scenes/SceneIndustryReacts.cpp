#include "scenes/SceneIndustryReacts.hpp"
#include "systems/PrimitiveIcon.hpp"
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
        {layout::towerBase(0), 26, 48, palette::InstGoogle, palette::AlertRed, "GOOGLE"},
        {layout::towerBase(1), 24, 46, palette::InstMeta, palette::AlertYellow, "META"},
        {layout::towerBase(2), 26, 48, palette::InstMicrosoft, palette::AlertRed, "MSFT"},
        {layout::towerBase(3), 24, 46, palette::InstAmazon, palette::AlertYellow, "AMZN"},
    };

    startups_.clear();
    for (int c = 0; c < 4; ++c) {
        for (int i = 0; i < 3; ++i) {
            Vector2 pos = guard.clusterPos({layout::CX, 180.0f + c * 28.0f}, i, 3, 22.0f);
            startups_.emplace_back(pos, 4, palette::InstOpenAI, "AI", NodeImportance::Minor);
            startups_.back().setDrawProgress(0.0f);
        }
    }

    capitalLines_.clear();
    for (size_t i = 0; i < startups_.size(); ++i) {
        capitalLines_.emplace_back(Vector2{20, 80}, startups_[i].position(),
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
    icon::drawGridBackground(sceneTime, alpha);

    DrawText("THE INDUSTRY", layout::CX - 32, layout::CAPTION_Y, 6,
             palette::WithAlpha(palette::AlertRed, alpha));
    DrawText("PANICKED.", layout::CX - 28, layout::CAPTION_Y + 10, 6,
             palette::WithAlpha(palette::ArchiveText, alpha));

    if (beats_.passed("alert_sweep", sceneTime)) {
        const float sweep = motion::loop(sceneTime * 0.8f, 1.0f);
        DrawRectangle(0, 0, px::snap(sweep * px::VW), px::VH,
                      palette::WithAlpha(palette::AlertRed, alpha * 0.1f * story.tensionLevel));
    }

    for (const auto& t : towers_) {
        const float flash = motion::pulse(sceneTime, 2.5f);
        icon::drawInstitutionTower(t.base, t.width, t.height, t.body, t.accent, sceneTime, flash, alpha);
        icon::drawAlertPanel({t.base.x - 8, t.base.y - t.height - 12}, 14, 8, flash, alpha);
    }

    for (auto& cl : capitalLines_) { cl.setAlpha(alpha * story.capitalIntensity); cl.draw(sceneTime); }
    for (auto& s : startups_) { s.setAlpha(s.alpha() * alpha); s.draw(sceneTime); }

    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
