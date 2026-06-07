#pragma once

#include "core/Scene.hpp"
#include "core/BeatTimeline.hpp"
#include "systems/AnimatedNode.hpp"
#include "systems/AnimatedEdge.hpp"
#include "systems/Timeline.hpp"
#include <vector>

class SceneComputeChanges : public Scene {
public:
    SceneComputeChanges();
    void onEnter(StoryState& story, CompositionGuard& guard) override;
    void update(float dt, float sceneTime, CameraRig& camera,
                StoryState& story, CompositionGuard& guard) override;
    void draw(float sceneTime, float alpha, CameraRig& camera,
              const StoryState& story) override;
    float duration() const override { return 11.0f; }
    const char* title() const override { return "Compute Becomes Gravity"; }
    const char* placard() const override { return "COMPUTE BECAME THE CONSTRAINT"; }
    int sceneIndex() const override { return 4; }

private:
    AnimatedNode openAI_;
    std::vector<Vector2> gpuPositions_;
    std::vector<AnimatedEdge> powerLines_;
    BeatTimeline beats_;
    Timeline timeline_;
    float nodePullY_ = 0.0f;
};
