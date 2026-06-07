#pragma once

#include "core/Scene.hpp"
#include "core/BeatTimeline.hpp"
#include "scenes/SceneTypes.hpp"
#include "systems/Timeline.hpp"
#include <vector>

class SceneBeforeAIRace : public Scene {
public:
    SceneBeforeAIRace();
    void onEnter(StoryState& story, CompositionGuard& guard) override;
    void update(float dt, float sceneTime, CameraRig& camera,
                StoryState& story, CompositionGuard& guard) override;
    void draw(float sceneTime, float alpha, CameraRig& camera,
              const StoryState& story) override;
    float duration() const override { return 9.0f; }
    const char* title() const override { return "AI Inside Giants"; }
    const char* placard() const override { return "2015: AI LIVED INSIDE THE GIANTS"; }
    int sceneIndex() const override { return 2; }

private:
    std::vector<TowerInst> towers_;
    BeatTimeline beats_;
    Timeline timeline_;
};
