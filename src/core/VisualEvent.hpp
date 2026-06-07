#pragma once
// Visual event vocabulary — scenes enqueue, processor applies with composition guard.

#include "raylib.h"
#include "core/StoryState.hpp"
#include "render/CameraRig.hpp"
#include <string>
#include <vector>

enum class VisualEventType {
    SpawnNode,
    ConnectNodes,
    SpawnLabel,
    TriggerShockwave,
    SpawnCapitalFlow,
    ActivateAlert,
    CameraPush,
    TimelineJump,
    SceneWipe
};

struct VisualEvent {
    VisualEventType type = VisualEventType::SpawnNode;
    float triggerTime = 0.0f;
    Vector2 posA{0, 0};
    Vector2 posB{0, 0};
    Color color = WHITE;
    std::string label;
    float magnitude = 1.0f;
    bool processed = false;
};

class VisualEventQueue {
public:
    void clear();
    void push(VisualEvent e);

    void process(float sceneTime, StoryState& story, CameraRig& camera);

    const std::vector<VisualEvent>& events() const { return events_; }

private:
    std::vector<VisualEvent> events_;
};
