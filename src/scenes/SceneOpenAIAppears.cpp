#include "scenes/SceneOpenAIAppears.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"
#include <cmath>
#include <cstring>

SceneOpenAIAppears::SceneOpenAIAppears()
    : openAI_({layout::CX, layout::FOCAL_Y - 20}, 10, palette::InstOpenAI, "OPENAI", NodeImportance::Major)
    , timeline_(layout::makeTimeline()) {}

void SceneOpenAIAppears::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("loading_ring", 0.0f);
    beats_.beat("node_spawn", 0.6f);
    beats_.beat("founder_reveal", 1.8f);
    beats_.beat("constellation", 4.0f);
    beats_.reset();
    constellation_ = false;

    towers_ = {
        {layout::towerBase(0), 26, 48, palette::InstGoogle, palette::InstGoogle, "GOOGLE"},
        {layout::towerBase(1), 24, 46, palette::InstMeta, palette::InstMeta, "META"},
    };
    openAI_.setDrawProgress(0.0f);
    founders_ = {
        {0.0f, "ALTMAN", 1.8f}, {1.05f, "MUSK", 2.1f}, {2.09f, "BROCKMAN", 2.4f},
        {3.14f, "SUTSKEVER", 2.7f}, {4.19f, "ZAREMBA", 3.0f}, {5.24f, "HOFFMAN", 3.3f},
    };
    timeline_.setActiveYear(2015);
}

void SceneOpenAIAppears::update(float dt, float sceneTime, CameraRig& /*camera*/,
                                StoryState& story, CompositionGuard& /*guard*/) {
    const float grow = motion::easeOutBack(motion::clamp01((sceneTime - 0.6f) / 1.2f));
    openAI_.setDrawProgress(grow);
    openAI_.setRadius(8.0f + grow * 5.0f);
    beats_.update(sceneTime, [&](const char* name) {
        if (std::strcmp(name, "constellation") == 0) constellation_ = true;
    });
    story.lerpToward(dt, 0.2f, 0.1f, 0.15f, 0.2f);
    openAI_.update(dt, sceneTime);
    timeline_.update(dt, sceneTime);
}

void SceneOpenAIAppears::draw(float sceneTime, float alpha, CameraRig& /*camera*/,
                              const StoryState& /*story*/) {
    icon::drawGridBackground(sceneTime, alpha);
    for (const auto& t : towers_) {
        icon::drawInstitutionTower(t.base, t.width, t.height, t.body, t.accent,
                                   sceneTime, 0.2f, alpha * 0.45f);
    }

    icon::drawLoadingRing({layout::CX, layout::FOCAL_Y - 20}, 18.0f,
                          motion::clamp01(sceneTime / 1.5f), palette::InstOpenAI, alpha);

    openAI_.setAlpha(alpha);
    openAI_.draw(sceneTime);

    DrawText("OPENAI FORMS.", layout::CX - 36, layout::CAPTION_Y, 7,
             palette::WithAlpha(palette::ArchiveText, alpha));

    for (const auto& f : founders_) {
        if (!beats_.passed("founder_reveal", sceneTime)) continue;
        const float appear = motion::smoothstep(f.appearTime, f.appearTime + 0.4f, sceneTime);
        const float a = alpha * appear;
        float angle = f.angle;
        float r = constellation_ ? 28.0f : 32.0f + motion::pulse(sceneTime, 1.0f) * 4.0f;
        if (constellation_) angle = f.angle * 0.5f;
        Vector2 pos = {layout::CX + std::cos(angle) * r, layout::FOCAL_Y - 20 + std::sin(angle) * r * 0.4f};
        icon::drawFounderBust(pos, palette::ResearchBlueGlow, a);
    }

    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
