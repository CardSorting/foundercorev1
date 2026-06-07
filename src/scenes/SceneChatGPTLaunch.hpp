#pragma once

#include "core/Scene.hpp"
#include "core/BeatTimeline.hpp"
#include "core/VisualEvent.hpp"
#include "systems/Timeline.hpp"
#include "systems/AnimatedNode.hpp"
#include <vector>

class SceneChatGPTLaunch : public Scene {
public:
    SceneChatGPTLaunch();
    void onEnter(StoryState& story, CompositionGuard& guard) override;
    void update(float dt, float sceneTime, CameraRig& camera,
                StoryState& story, CompositionGuard& guard) override;
    void draw(float sceneTime, float alpha, CameraRig& camera,
              const StoryState& story) override;
    float duration() const override { return 11.0f; }
    const char* title() const override { return "ChatGPT Launch"; }
    const char* placard() const override { return "NOV 2022: CHATGPT"; }
    int sceneIndex() const override { return 7; }

private:
    BeatTimeline beats_;
    VisualEventQueue events_;
    Timeline timeline_;
    AnimatedNode openAI_;
    struct BurstIcon { Vector2 dir; const char* label; };
    std::vector<BurstIcon> bursts_;
    std::vector<Vector2> userDots_;
};
