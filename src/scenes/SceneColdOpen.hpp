#pragma once

#include "core/Scene.hpp"
#include "core/BeatTimeline.hpp"
#include "core/VisualEvent.hpp"
#include "core/Layout.hpp"
#include "systems/Timeline.hpp"
#include "scenes/SceneTypes.hpp"
#include <vector>

class SceneColdOpen : public Scene {
public:
    SceneColdOpen();
    void onEnter(StoryState& story, CompositionGuard& guard) override;
    void update(float dt, float sceneTime, CameraRig& camera,
                StoryState& story, CompositionGuard& guard) override;
    void draw(float sceneTime, float alpha, CameraRig& camera,
              const StoryState& story) override;
    float duration() const override { return 5.0f; }
    const char* title() const override { return "Cold Open"; }
    const char* placard() const override { return "ONE CHATBOT CHANGED TECH"; }
    const char* hookLine() const override { return "ONE CHATBOT CHANGED TECH."; }
    int sceneIndex() const override { return 0; }

private:
    BeatTimeline beats_;
    VisualEventQueue events_;
    Timeline timeline_;
    std::vector<TowerInst> towers_;
    std::vector<Vector2> startups_;
    float alertPhase_ = 0.0f;
};
