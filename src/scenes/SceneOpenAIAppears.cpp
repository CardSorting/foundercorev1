#include "scenes/SceneOpenAIAppears.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/CivilizationOS.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"
#include <cmath>
#include <cstring>

SceneOpenAIAppears::SceneOpenAIAppears()
    : openAI_({layout::CX(), layout::FOCAL_Y()}, 12, palette::InstOpenAI, "OPENAI", NodeImportance::Major)
    , timeline_(layout::makeTimeline()) {
    openAI_.setEvolution(icon::OpenAIEvolution::Research);
}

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
        {{100, 180}, 24, 70, palette::InstGoogle, palette::InstGoogle, "GOOGLE"},
        {{220, 180}, 24, 70, palette::InstMeta, palette::InstMeta, "META"},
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
                              const StoryState& story) {
    civ::drawBackdrop(sceneTime, alpha, 3, palette::InstOpenAI);
    civ::drawCenterReticle(sceneTime, palette::InstOpenAI, alpha);
    for (const auto& t : towers_) {
        icon::drawInstitutionTowerEx(t.base, t.width, t.height, t.body, t.accent, t.name,
                                     sceneTime, 0.2f, alpha * 0.45f);
    }

    icon::drawLoadingRing({layout::CX(), layout::FOCAL_Y()}, 20.0f,
                          motion::clamp01(sceneTime / 1.5f), palette::InstOpenAI, alpha);

    openAI_.setAlpha(alpha);
    openAI_.draw(sceneTime);

    int founderIndex = 0;
    for (const auto& f : founders_) {
        if (!beats_.passed("founder_reveal", sceneTime)) continue;
        const float appear = motion::smoothstep(f.appearTime, f.appearTime + 0.4f, sceneTime);
        const float a = alpha * appear;
        const float side = (founderIndex % 2 == 0) ? -1.0f : 1.0f;
        const float row = static_cast<float>(founderIndex / 2);
        const float pull = constellation_ ? 0.0f : motion::pulse(sceneTime + founderIndex, 1.0f) * 5.0f;
        Vector2 pos = {layout::CX() + side * (50.0f + pull), layout::FOCAL_Y() - 40.0f + row * 24.0f};
        if (constellation_) {
            DrawLine(px::snap(pos.x), px::snap(pos.y), px::snap(openAI_.position().x),
                     px::snap(openAI_.position().y),
                     palette::WithAlpha(palette::ResearchBlueDim, 0.28f * a));
        }
        icon::drawFounderBustEx(pos, f.name, palette::ResearchBlueGlow, sceneTime + founderIndex, a);
        if (appear > 0.9f) {
            placard::drawNameplate({pos.x, pos.y + 8.0f}, f.name, palette::InstOpenAI, a * 0.72f);
        }
        ++founderIndex;
    }

    civ::drawEditorialFrame({"2015", "OPENAI FORMS.", "A NEW INSTITUTION.",
                             "STORY ENGINE", "FOUNDERS / NODE LOCK",
                             "INDEPENDENT RESEARCH ENTITY", palette::InstOpenAI, 3, 3},
                            story, sceneTime, alpha);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
