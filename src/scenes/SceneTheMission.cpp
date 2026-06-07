#include "scenes/SceneTheMission.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"
#include <cmath>

SceneTheMission::SceneTheMission()
    : openAI_({layout::CX, layout::FOCAL_Y}, 11, palette::InstOpenAI, "OPENAI", NodeImportance::Major)
    , timeline_(layout::makeTimeline()) {}

void SceneTheMission::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("mission_cards", 0.5f);
    beats_.beat("papers_flow", 2.5f);
    beats_.beat("orbit_slow", 5.5f);
    beats_.reset();

    cards_ = {
        {"SAFETY", 0.0f, palette::ResearchBlue},
        {"ALIGN", 2.094f, palette::ComputeGreen},
        {"HUMAN", 4.189f, palette::NeutralPaperBar},
    };
    paperPositions_ = {{40, 140}, {230, 130}, {50, 260}, {220, 270}, {layout::CX, 300}};

    edges_.clear();
    for (const auto& p : paperPositions_) {
        edges_.emplace_back(openAI_.position(), p, palette::ResearchBlueDim, EdgeKind::Research);
        edges_.back().setDrawProgress(0.0f);
    }
    timeline_.setActiveYear(2016);
}

void SceneTheMission::update(float dt, float sceneTime, CameraRig& /*camera*/,
                             StoryState& story, CompositionGuard& /*guard*/) {
    openAI_.update(dt, sceneTime);
    if (beats_.passed("papers_flow", sceneTime)) {
        for (size_t i = 0; i < edges_.size(); ++i) {
            edges_[i].setFrom(openAI_.position());
            edges_[i].setDrawProgress(motion::delayedLerp(0.0f, 1.0f, sceneTime, 2.5f + i * 0.15f, 0.5f));
            edges_[i].update(dt, sceneTime);
        }
    }
    story.lerpToward(dt, 0.15f, 0.12f, 0.1f, 0.2f);
    timeline_.update(dt, sceneTime);
}

void SceneTheMission::draw(float sceneTime, float alpha, CameraRig& /*camera*/,
                           const StoryState& /*story*/) {
    icon::drawGridBackground(sceneTime, alpha);

    DrawText("BUILD AGI SAFELY.", layout::CX - 42, layout::CAPTION_Y, 6,
             palette::WithAlpha(palette::ArchiveText, alpha));

    for (auto& e : edges_) { e.setAlpha(alpha * 0.7f); e.draw(sceneTime); }
    for (size_t i = 0; i < paperPositions_.size(); ++i) {
        const float a = alpha * motion::delayedLerp(0.0f, 1.0f, sceneTime, 2.5f + i * 0.15f, 0.4f);
        icon::drawPaperIcon(paperPositions_[i], a);
    }

    const float orbitSpeed = beats_.passed("orbit_slow", sceneTime) ? 0.12f : 0.25f;
    DrawCircleLines(layout::CX, layout::FOCAL_Y, 40, palette::WithAlpha(palette::ResearchBlueDim, 0.2f * alpha));
    for (const auto& card : cards_) {
        if (!beats_.passed("mission_cards", sceneTime)) continue;
        const float angle = sceneTime * orbitSpeed + card.phase;
        Vector2 pos = {layout::CX + std::cos(angle) * 40.0f, layout::FOCAL_Y + std::sin(angle) * 18.0f};
        icon::drawDoctrineCard(pos, card.label, card.accent, alpha);
    }

    openAI_.setAlpha(alpha);
    openAI_.draw(sceneTime);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
