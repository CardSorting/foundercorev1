#pragma once

#include "core/Scene.hpp"
#include "core/BeatTimeline.hpp"
#include "systems/AnimatedNode.hpp"
#include "systems/AnimatedEdge.hpp"
#include "systems/Timeline.hpp"
#include <vector>

class SceneTheMission : public Scene {
public:
    SceneTheMission();
    void onEnter(StoryState& story, CompositionGuard& guard) override;
    void update(float dt, float sceneTime, CameraRig& camera,
                StoryState& story, CompositionGuard& guard) override;
    void draw(float sceneTime, float alpha, CameraRig& camera,
              const StoryState& story) override;
    float duration() const override { return 8.0f; }
    const char* title() const override { return "The Original Mission"; }
    const char* placard() const override { return "THE MISSION: BUILD AGI SAFELY"; }
    int sceneIndex() const override { return 4; }

private:
    AnimatedNode openAI_;
    std::vector<Vector2> paperPositions_;
    std::vector<AnimatedEdge> edges_;
    BeatTimeline beats_;
    Timeline timeline_;
    struct OrbitCard { const char* label; float phase; Color accent; };
    std::vector<OrbitCard> cards_;
};
