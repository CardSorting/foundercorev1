#pragma once

#include "core/Scene.hpp"
#include "core/StoryState.hpp"
#include "core/CompositionGuard.hpp"
#include "core/TempoController.hpp"
#include "core/TransitionEffect.hpp"
#include "render/CameraRig.hpp"
#include <memory>
#include <vector>

class SceneDirector {
public:
    void addScene(std::unique_ptr<Scene> scene);
    void start();

    void update(float dt);
    void draw();

    void goToScene(int index);
    void restart();
    void setAttractLoop(bool loop) { attractLoop_ = loop; }

    TempoController& tempo() { return tempo_; }
    StoryState& story() { return story_; }
    CompositionGuard& guard() { return guard_; }

    int currentIndex() const { return currentIndex_; }
    int sceneCount() const { return static_cast<int>(scenes_.size()); }
    float sceneTime() const { return sceneTime_; }
    float totalTime() const { return totalTime_; }
    bool isFinished() const { return finished_; }
    bool isPaused() const { return paused_; }
    void togglePaused() { paused_ = !paused_; }
    CameraRig& camera() { return camera_; }

private:
    void beginTransition(int toIndex);
    float transitionDuration(int fromScene) const;

    std::vector<std::unique_ptr<Scene>> scenes_;
    CameraRig camera_;
    StoryState story_;
    CompositionGuard guard_;
    TempoController tempo_;
    int currentIndex_ = 0;
    float sceneTime_ = 0.0f;
    float totalTime_ = 0.0f;
    bool finished_ = false;
    bool started_ = false;
    bool attractLoop_ = true;
    bool paused_ = false;

    bool transitioning_ = false;
    int transitionFrom_ = 0;
    int transitionTo_ = 0;
    float transitionT_ = 0.0f;
    float transitionDur_ = 0.4f;
    TransitionKind transitionKind_ = TransitionKind::Crossfade;
};
