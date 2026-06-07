#include "scenes/SceneColdOpen.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/Placard.hpp"
#include "systems/AnimatedEdge.hpp"
#include "render/Palette.hpp"
#include "core/Motion.hpp"
#include <cstdlib>

SceneColdOpen::SceneColdOpen() : timeline_(layout::makeTimeline()) {}

void SceneColdOpen::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("hook_text", 0.0f);
    beats_.beat("tower_flash", 0.4f);
    beats_.beat("startup_flood", 1.2f);
    beats_.beat("capital_flood", 2.0f);
    beats_.beat("chat_multiply", 3.0f);
    beats_.reset();

    events_.clear();
    events_.push({VisualEventType::ActivateAlert, 0.5f, {}, {}, palette::AlertRed, "", 1.0f});
    events_.push({VisualEventType::SpawnCapitalFlow, 2.0f, {}, {}, palette::CapitalGold, "", 1.0f});
    events_.push({VisualEventType::TriggerShockwave, 3.0f, layout::focal(), {}, palette::ArchiveText, "", 1.0f});

    towers_ = {
        {layout::towerBase(0), 28, 52, palette::InstGoogle, palette::AlertRed, "GOOGLE"},
        {layout::towerBase(1), 26, 50, palette::InstMeta, palette::AlertYellow, "META"},
        {layout::towerBase(2), 28, 52, palette::InstMicrosoft, palette::AlertRed, "MSFT"},
        {layout::towerBase(3), 26, 50, palette::InstAmazon, palette::AlertYellow, "AMZN"},
    };

    startups_.clear();
    for (int i = 0; i < 16; ++i) {
        startups_.push_back(guard.clusterPos({layout::CX, 220.0f}, i, 16, 18.0f));
    }

    timeline_.setActiveYear(2022);
    alertPhase_ = 0.0f;
}

void SceneColdOpen::update(float dt, float sceneTime, CameraRig& camera,
                           StoryState& story, CompositionGuard& guard) {
    (void)guard;
    alertPhase_ += dt * 3.0f;
    beats_.update(sceneTime, [&](const char* name) {
        (void)name;
    });
    events_.process(sceneTime, story, camera);
    story.lerpToward(dt, 0.95f, 0.85f, 0.95f, 0.5f, 6.0f);
    timeline_.update(dt, sceneTime);
}

void SceneColdOpen::draw(float sceneTime, float alpha, CameraRig& /*camera*/,
                         const StoryState& story) {
    icon::drawGridBackground(sceneTime, alpha * 0.8f);

    const float flash = motion::pulse(alertPhase_, 2.5f);
    DrawRectangle(0, 0, px::VW, px::VH,
                  palette::WithAlpha(palette::AlertRed, alpha * flash * 0.08f * story.tensionLevel));

    // Hook — instant read
    DrawText("ONE CHATBOT", layout::CX - 38, 52, 8, palette::WithAlpha(palette::ArchiveText, alpha));
    DrawText("CHANGED TECH.", layout::CX - 42, 64, 8, palette::WithAlpha(palette::CapitalGold, alpha));

    const float towerT = motion::smoothstep(0.3f, 0.8f, sceneTime);
    for (size_t i = 0; i < towers_.size(); ++i) {
        icon::drawInstitutionTower(towers_[i].base, towers_[i].width, towers_[i].height,
                                   towers_[i].body, towers_[i].accent, sceneTime + i,
                                   flash, alpha * towerT);
        icon::drawAlertPanel({towers_[i].base.x - 8, towers_[i].base.y - towers_[i].height - 14},
                             16, 10, flash, alpha * towerT);
    }

    const float startupT = motion::smoothstep(1.0f, 2.5f, sceneTime);
    for (size_t i = 0; i < startups_.size(); ++i) {
        const float a = alpha * startupT * motion::smoothstep(1.0f + i * 0.05f, 1.4f + i * 0.05f, sceneTime);
        DrawCircle(px::snap(startups_[i].x), px::snap(startups_[i].y), 3,
                   palette::WithAlpha(palette::InstOpenAI, a));
    }

    if (beats_.passed("capital_flood", sceneTime)) {
        for (int i = 0; i < 6; ++i) {
            const float t = motion::loop(sceneTime + i * 0.2f, 0.8f);
            Vector2 from = {20.0f, 100.0f + i * 12.0f};
            Vector2 to = {layout::CX + (i - 3) * 20.0f, 200.0f};
            AnimatedEdge e(from, to, palette::CapitalGold, EdgeKind::Capital);
            e.setAlpha(alpha * story.capitalIntensity);
            e.update(0.016f, sceneTime);
            e.draw(sceneTime);
        }
    }

    if (beats_.passed("chat_multiply", sceneTime)) {
        for (int i = 0; i < 5; ++i) {
            icon::drawChatWindow({40.0f + i * 38.0f, 120.0f, 34, 22}, "...", 3,
                                 motion::pulse(sceneTime + i, 2.0f), alpha * 0.7f);
        }
    }

    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
