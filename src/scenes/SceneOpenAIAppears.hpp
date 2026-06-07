#pragma once

#include "core/Scene.hpp"
#include "core/BeatTimeline.hpp"
#include "scenes/SceneTypes.hpp"
#include "systems/AnimatedNode.hpp"
#include "systems/Timeline.hpp"
#include <vector>

struct FounderEntry { float angle; const char* name; float appearTime; };

class SceneOpenAIAppears : public Scene {
public:
    SceneOpenAIAppears();
    void onEnter(StoryState& story, CompositionGuard& guard) override;
    void update(float dt, float sceneTime, CameraRig& camera,
                StoryState& story, CompositionGuard& guard) override;
    void draw(float sceneTime, float alpha, CameraRig& camera,
              const StoryState& story) override;
    float duration() const override { return 9.0f; }
    const char* title() const override { return "OpenAI Forms"; }
    const char* placard() const override { return "OPENAI FORMS"; }
    int sceneIndex() const override { return 3; }

private:
    std::vector<TowerInst> towers_;
    AnimatedNode openAI_;
    std::vector<FounderEntry> founders_;
    BeatTimeline beats_;
    Timeline timeline_;
    bool constellation_ = false;
};
