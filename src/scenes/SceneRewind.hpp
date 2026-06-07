#pragma once

#include "core/BeatTimeline.hpp"
#include "core/Scene.hpp"
#include "systems/Timeline.hpp"

class SceneRewind : public Scene {
public:
    SceneRewind();
    void onEnter(StoryState& story, CompositionGuard& guard) override;
    void update(float dt, float sceneTime, CameraRig& camera,
                StoryState& story, CompositionGuard& guard) override;
    void draw(float sceneTime, float alpha, CameraRig& camera,
              const StoryState& story) override;
    float duration() const override { return 4.0f; }
    const char* title() const override { return "Rewind"; }
    const char* placard() const override { return "REWIND: HISTORY COMPRESSES"; }
    const char* hookLine() const override { return "REWIND THE AI ERA."; }
    int sceneIndex() const override { return 1; }

private:
    BeatTimeline beats_;
    Timeline timeline_;
};
