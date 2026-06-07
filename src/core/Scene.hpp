#pragma once

#include "render/CameraRig.hpp"
#include "core/StoryState.hpp"
#include "core/CompositionGuard.hpp"

class Scene {
public:
    virtual ~Scene() = default;

    virtual void onEnter(StoryState& story, CompositionGuard& guard) {
        (void)story;
        guard.reset();
    }
    virtual void onExit() {}

    virtual void update(float dt, float sceneTime, CameraRig& camera,
                        StoryState& story, CompositionGuard& guard) = 0;
    virtual void draw(float sceneTime, float alpha, CameraRig& camera,
                      const StoryState& story) = 0;

    virtual float duration() const { return 9.0f; }
    virtual const char* title() const = 0;
    virtual const char* placard() const = 0;
    virtual const char* hookLine() const { return nullptr; }
    virtual int sceneIndex() const { return 0; }
};
