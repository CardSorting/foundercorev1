#include "scenes/SceneColdOpen.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/CivilizationOS.hpp"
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
        {{84, 165}, 30, 64, palette::InstGoogle, palette::AlertRed, "GOOGLE"},
        {{236, 163}, 30, 68, palette::InstMeta, palette::AlertYellow, "META"},
        {{124, 178}, 26, 52, palette::InstMicrosoft, palette::AlertRed, "MSFT"},
        {{196, 180}, 26, 48, palette::InstAmazon, palette::AlertYellow, "AMZN"},
    };

    startups_.clear();
    for (int i = 0; i < 16; ++i) {
        const float col = static_cast<float>((i % 4) - 1.5f);
        const float row = static_cast<float>(i / 4);
        startups_.push_back({layout::CX() + col * 26.0f, 172.0f - row * 12.0f});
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
    civ::drawBackdrop(sceneTime, alpha, 5, palette::AlertRed);
    
    // PREMONITION: Startup node ghosts
    if (sceneTime < 1.2f) {
        for (int i = 0; i < 8; i++) {
            const float a = 0.05f * alpha * motion::pulse(sceneTime + i, 1.0f);
            DrawCircleLines(px::snap(40 + i * 34), px::snap(80 + (i % 3) * 15), 4, palette::WithAlpha(palette::InstOpenAI, a));
        }
    }

    civ::drawSignalRain(12, layout::CENTER_Y() + 4, px::VW - 24, layout::CENTER_H() - 8, 28,
                        palette::AlertRed, sceneTime, alpha);
    civ::drawCenterReticle(sceneTime, palette::AlertRed, alpha);

    const float flash = motion::pulse(alertPhase_, 2.5f);
    DrawRectangle(0, 0, px::VW, px::VH,
                  palette::WithAlpha(palette::AlertRed, alpha * flash * 0.08f * story.tensionLevel));

    civ::drawImpactFlash(sceneTime, 0.4f, palette::AlertRed, alpha);
    civ::drawImpactFlash(sceneTime, 1.2f, palette::InstOpenAI, alpha);
    civ::drawImpactFlash(sceneTime, 2.0f, palette::CapitalGold, alpha);
    civ::drawImpactFlash(sceneTime, 3.0f, palette::ArchiveText, alpha);

    const float towerT = motion::smoothstep(0.3f, 0.8f, sceneTime);
    for (size_t i = 0; i < towers_.size(); ++i) {
        icon::drawInstitutionTowerEx(towers_[i].base, towers_[i].width, towers_[i].height,
                                     towers_[i].body, towers_[i].accent, towers_[i].name,
                                     sceneTime + i, flash, alpha * towerT * 0.55f);
        icon::drawAlertPanel({towers_[i].base.x - 8, towers_[i].base.y - towers_[i].height - 14},
                             16, 10, flash, alpha * towerT);
    }

    const Rectangle terminal = {layout::CX() - 100, 60, 200, 80};
    icon::drawChatWindow(terminal, "What changed tech?", 18,
                         motion::pulse(sceneTime, 1.5f), sceneTime, alpha * 0.45f);

    icon::drawTokenStream(terminal, motion::smoothstep(0.5f, 2.2f, sceneTime),
                          palette::TerminalWhite, sceneTime, alpha * 0.82f);
    DrawText("PUBLIC AI", layout::CX() - 22, 145, 6,
             palette::WithAlpha(palette::TerminalWhite, alpha * motion::smoothstep(0.6f, 1.1f, sceneTime)));
    icon::drawMachineLabel(layout::CX() - 80, 140, "INTERFACE BREACH", palette::AlertRed,
                           alpha * motion::smoothstep(0.8f, 1.5f, sceneTime));
    civ::drawAdoptionCounter(layout::CX() - 60, 155, 120, story.adoptionLevel, palette::ArchiveText,
                             sceneTime, alpha * motion::smoothstep(0.8f, 1.4f, sceneTime));

    const float startupT = motion::smoothstep(1.0f, 2.5f, sceneTime);
    for (size_t i = 0; i < startups_.size(); ++i) {
        const float a = alpha * startupT * motion::smoothstep(1.0f + i * 0.05f, 1.4f + i * 0.05f, sceneTime);
        const float sparkY = startups_[i].y - motion::loop(sceneTime * 2.5f + i * 0.2f, 1.0f) * 30.0f;
        DrawCircle(px::snap(startups_[i].x), px::snap(sparkY), 2,
                   palette::WithAlpha(palette::InstOpenAI, a * (1.0f - motion::loop(sceneTime * 2.5f + i * 0.2f, 1.0f))));
        // Glowing spark trail
        DrawLine(px::snap(startups_[i].x), px::snap(sparkY), px::snap(startups_[i].x), px::snap(sparkY + 6), palette::WithAlpha(palette::InstOpenAI, a * 0.3f));
    }

    if (beats_.passed("capital_flood", sceneTime)) {
        for (int i = 0; i < 8; ++i) {
            Vector2 from = {32.0f + i * 36.0f, 40.0f};
            Vector2 to = {layout::CX() + (i - 3.5f) * 20.0f, 180.0f};
            AnimatedEdge e(from, to, palette::CapitalGold, EdgeKind::Capital);
            e.setAlpha(alpha * story.capitalIntensity);
            e.update(0.016f, sceneTime);
            e.draw(sceneTime);
        }
    }

    if (beats_.passed("chat_multiply", sceneTime)) {
        for (int i = 0; i < 4; ++i) {
            const float y = 70.0f + i * 28.0f - motion::loop(sceneTime + i * 0.1f, 1.0f) * 16.0f;
            icon::drawDoctrineCard({layout::CX() + ((i % 2) ? 80.0f : -80.0f), y},
                                   "...", palette::InstOpenAI, alpha * 0.55f);
        }
    }

    civ::drawEditorialFrame({"2022", "ONE CHATBOT CHANGED TECH.", "WHAT HAPPENED?",
                             "ATTENTION ECONOMY", "ALERTS / CAPITAL / USERS",
                             "NEW PAYOFF EVERY 1.25S", palette::AlertRed, 0, 0},
                            story, sceneTime, alpha);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
