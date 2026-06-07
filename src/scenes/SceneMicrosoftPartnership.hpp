#pragma once

#include "core/Scene.hpp"
#include "core/BeatTimeline.hpp"
#include "systems/AnimatedNode.hpp"
#include "systems/AnimatedEdge.hpp"
#include "systems/Timeline.hpp"

class SceneMicrosoftPartnership : public Scene {
public:
    SceneMicrosoftPartnership();
    void onEnter(StoryState& story, CompositionGuard& guard) override;
    void update(float dt, float sceneTime, CameraRig& camera,
                StoryState& story, CompositionGuard& guard) override;
    void draw(float sceneTime, float alpha, CameraRig& camera,
              const StoryState& story) override;
    float duration() const override { return 9.0f; }
    const char* title() const override { return "Microsoft Alliance"; }
    const char* placard() const override { return "2019: MICROSOFT ENTERS"; }
    int sceneIndex() const override { return 5; }

private:
    AnimatedNode microsoft_;
    AnimatedNode openAI_;
    AnimatedEdge pipeline_;
    BeatTimeline beats_;
    Timeline timeline_;
};
