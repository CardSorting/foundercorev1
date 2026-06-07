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
        {{76, 310}, 34, 96, palette::InstGoogle, palette::AlertRed, "GOOGLE"},
        {{194, 306}, 34, 100, palette::InstMeta, palette::AlertYellow, "META"},
        {{112, 334}, 30, 76, palette::InstMicrosoft, palette::AlertRed, "MSFT"},
        {{158, 338}, 30, 72, palette::InstAmazon, palette::AlertYellow, "AMZN"},
    };

    startups_.clear();
    for (int i = 0; i < 16; ++i) {
        const float col = static_cast<float>((i % 4) - 1.5f);
        const float row = static_cast<float>(i / 4);
        startups_.push_back({layout::CX + col * 22.0f, 322.0f - row * 18.0f});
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

    // Hook — instant read in the top zone.
    DrawText("ONE CHATBOT", layout::CX - 48, layout::HEADER_Y, 10,
             palette::WithAlpha(palette::ArchiveText, alpha));
    DrawText("CHANGED TECH.", layout::CX - 52, layout::HEADER_Y + 16, 10,
             palette::WithAlpha(palette::CapitalGold, alpha));

    const float towerT = motion::smoothstep(0.3f, 0.8f, sceneTime);
    for (size_t i = 0; i < towers_.size(); ++i) {
        icon::drawInstitutionTower(towers_[i].base, towers_[i].width, towers_[i].height,
                                   towers_[i].body, towers_[i].accent, sceneTime + i,
                                   flash, alpha * towerT * 0.55f);
        icon::drawAlertPanel({towers_[i].base.x - 8, towers_[i].base.y - towers_[i].height - 14},
                             16, 10, flash, alpha * towerT);
    }

    const Rectangle terminal = {34, 138, 202, 92};
    icon::drawChatWindow(terminal, "What changed tech?", 18,
                         motion::pulse(sceneTime, 1.5f), alpha);
    DrawText("PUBLIC AI", layout::CX - 22, 242, 6,
             palette::WithAlpha(palette::ArchiveText, alpha * motion::smoothstep(0.6f, 1.1f, sceneTime)));

    const float startupT = motion::smoothstep(1.0f, 2.5f, sceneTime);
    for (size_t i = 0; i < startups_.size(); ++i) {
        const float a = alpha * startupT * motion::smoothstep(1.0f + i * 0.05f, 1.4f + i * 0.05f, sceneTime);
        DrawCircle(px::snap(startups_[i].x), px::snap(startups_[i].y), 3,
                   palette::WithAlpha(palette::InstOpenAI, a));
    }

    if (beats_.passed("capital_flood", sceneTime)) {
        for (int i = 0; i < 8; ++i) {
            Vector2 from = {28.0f + i * 22.0f, 96.0f};
            Vector2 to = {layout::CX + (i - 3.5f) * 15.0f, 336.0f};
            AnimatedEdge e(from, to, palette::CapitalGold, EdgeKind::Capital);
            e.setAlpha(alpha * story.capitalIntensity);
            e.update(0.016f, sceneTime);
            e.draw(sceneTime);
        }
    }

    if (beats_.passed("chat_multiply", sceneTime)) {
        for (int i = 0; i < 5; ++i) {
            const float y = 120.0f + i * 34.0f - motion::loop(sceneTime + i * 0.1f, 1.0f) * 22.0f;
            icon::drawDoctrineCard({layout::CX + ((i % 2) ? 74.0f : -74.0f), y},
                                   "...", palette::InstOpenAI, alpha * 0.55f);
        }
    }

    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
