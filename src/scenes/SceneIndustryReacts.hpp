#pragma once

#include "core/Scene.hpp"
#include "core/BeatTimeline.hpp"
#include "scenes/SceneTypes.hpp"
#include "systems/AnimatedNode.hpp"
#include "systems/AnimatedEdge.hpp"
#include "systems/Timeline.hpp"
#include <vector>

class SceneIndustryReacts : public Scene {
public:
    SceneIndustryReacts();
    void onEnter(StoryState& story, CompositionGuard& guard) override;
    void update(float dt, float sceneTime, CameraRig& camera,
                StoryState& story, CompositionGuard& guard) override;
    void draw(float sceneTime, float alpha, CameraRig& camera,
              const StoryState& story) override;
    float duration() const override { return 9.0f; }
    const char* title() const override { return "Industry Panic"; }
    const char* placard() const override { return "THE INDUSTRY PANICKED"; }
    int sceneIndex() const override { return 7; }

private:
    std::vector<TowerInst> towers_;
    std::vector<AnimatedNode> startups_;
    std::vector<AnimatedEdge> capitalLines_;
    BeatTimeline beats_;
    Timeline timeline_;
};
