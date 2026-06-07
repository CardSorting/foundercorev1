#include "scenes/SceneComputeChanges.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/CivilizationOS.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"

SceneComputeChanges::SceneComputeChanges()
    : openAI_({(float)layout::CX(), 85}, 12, palette::InstOpenAI, "OPENAI", NodeImportance::Major)
    , timeline_(layout::makeTimeline()) {
    openAI_.setEvolution(icon::OpenAIEvolution::Compute);
}

void SceneComputeChanges::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("gpu_rise", 0.8f);
    beats_.beat("heat_spike", 2.2f);
    beats_.beat("gpu_multiply", 3.5f);
    beats_.beat("power_thicken", 5.0f);
    beats_.beat("node_pressure", 6.8f);
    beats_.beat("node_pull", 8.2f);
    beats_.reset();
    nodePullY_ = 0.0f;

    gpuPositions_.clear();
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 4; ++col) {
            gpuPositions_.push_back({layout::CX() - 48.0f + col * 32.0f, 172.0f - row * 10.0f});
        }
    }
    powerLines_.clear();
    powerLines_.emplace_back(Vector2{(float)layout::CX(), 173}, openAI_.position(), palette::ComputeGreen, EdgeKind::Compute);
    powerLines_.emplace_back(Vector2{104, 168}, openAI_.position(), palette::ComputeGreen, EdgeKind::Compute);
    powerLines_.emplace_back(Vector2{216, 168}, openAI_.position(), palette::ComputeGreen, EdgeKind::Compute);
    timeline_.setActiveYear(2018);
}

void SceneComputeChanges::update(float dt, float sceneTime, CameraRig& /*camera*/,
                                 StoryState& story, CompositionGuard& /*guard*/) {
    const float industrial = motion::smoothstep(2.0f, 8.0f, sceneTime);
    openAI_.setColor(palette::Lerp(palette::InstOpenAI, palette::GPUPurple, industrial * 0.5f));
    if (beats_.passed("node_pull", sceneTime)) {
        nodePullY_ = motion::lerp(nodePullY_, 15.0f, dt * 2.0f);
        openAI_.setPosition({(float)layout::CX(), 85.0f + nodePullY_});
    }
    for (auto& e : powerLines_) {
        e.setTo(openAI_.position());
        e.setDrawProgress(motion::smoothstep(4.0f, 7.0f, sceneTime));
        e.update(dt, sceneTime);
    }
    story.lerpToward(dt, 0.25f, 0.1f, 0.2f, 0.85f, 3.0f);
    openAI_.update(dt, sceneTime);
    timeline_.update(dt, sceneTime);
}

void SceneComputeChanges::draw(float sceneTime, float alpha, CameraRig& /*camera*/,
                               const StoryState& story) {
    civ::drawBackdrop(sceneTime, alpha, 4, palette::ComputeGreen);
    civ::drawSignalRain(28, layout::CENTER_Y() + 10, 214, layout::CENTER_H() - 20, 34,
                        palette::ComputeGreen, sceneTime, alpha);
    civ::drawCenterReticle(sceneTime, palette::ComputeGreen, alpha);
    civ::drawImpactFlash(sceneTime, 1.0f, palette::ComputeGreen, alpha);
    civ::drawImpactFlash(sceneTime, 3.0f, palette::GPUPurple, alpha);

    for (int i = 0; i < 6; ++i) {
        const float heat = story.computeIntensity * motion::pulse(sceneTime + i * 0.2f, 1.2f);
        DrawRectangle(40 + i * 44, 173 - px::snap(heat * 27.0f), 16, px::snap(heat * 27.0f),
                      palette::WithAlpha(palette::AlertRed, alpha * 0.25f));
    }
    icon::drawInstitutionTowerEx({258, 172}, 28, 61, palette::InstNvidia, palette::ComputeGreen,
                                 "NVIDIA", sceneTime, story.computeIntensity,
                                 alpha * motion::smoothstep(2.2f, 4.4f, sceneTime) * 0.78f);
    icon::drawDataCenterRack({(float)layout::CX(), 168}, 120, 21, sceneTime, alpha);

    const int gpuCount = beats_.passed("gpu_multiply", sceneTime)
        ? static_cast<int>(gpuPositions_.size())
        : static_cast<int>(gpuPositions_.size() / 2);

    for (int i = 0; i < gpuCount; ++i) {
        const float appear = motion::delayedLerp(0.0f, 1.0f, sceneTime, 1.0f + i * 0.03f, 0.25f);
        const float heat = story.computeIntensity * motion::pulse(sceneTime + i * 0.1f, 1.5f);
        icon::drawGpuBlock(gpuPositions_[i], 14, 10, palette::GPUPurple, sceneTime, heat, alpha * appear);
    }

    for (auto& e : powerLines_) { e.setAlpha(alpha); e.draw(sceneTime); }
    openAI_.setAlpha(alpha);
    openAI_.draw(sceneTime);
    DrawText("GPU MULTIPLICATION", layout::CX() - 53, 53, 6,
             palette::WithAlpha(palette::ComputeGreen, alpha * motion::smoothstep(3.0f, 4.0f, sceneTime)));
    DrawText("HEAT / POWER / SCALE", layout::CX() - 48, 163, 5,
             palette::WithAlpha(palette::ArchiveMuted, alpha * story.computeIntensity));
    icon::drawMachineLabel(38, 59, "LOAD SYNC", palette::ComputeGreen,
                           alpha * motion::smoothstep(4.0f, 5.2f, sceneTime));
    icon::drawMachineLabel(213, 59, "GPU FORTRESS", palette::ComputeGreen,
                           alpha * motion::smoothstep(3.0f, 4.2f, sceneTime));

    civ::drawEditorialFrame({"2018", "COMPUTE BECAME GRAVITY.", "INFRASTRUCTURE TOOK OVER.",
                             "VISUAL TENSION", "GPU TOWERS / HEAT BARS",
                             "CAPACITY BECOMES STRATEGY", palette::ComputeGreen, 5, 4},
                            story, sceneTime, alpha);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
