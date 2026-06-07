#include "core/VisualEvent.hpp"
#include "core/Motion.hpp"

void VisualEventQueue::clear() { events_.clear(); }

void VisualEventQueue::push(VisualEvent e) { events_.push_back(std::move(e)); }

void VisualEventQueue::process(float sceneTime, StoryState& story, CameraRig& camera) {
    for (auto& e : events_) {
        if (e.processed || sceneTime < e.triggerTime) continue;
        e.processed = true;

        switch (e.type) {
            case VisualEventType::TriggerShockwave:
                story.adoptionLevel = motion::clamp01(story.adoptionLevel + 0.3f * e.magnitude);
                break;
            case VisualEventType::SpawnCapitalFlow:
                story.capitalIntensity = motion::clamp01(story.capitalIntensity + 0.25f * e.magnitude);
                break;
            case VisualEventType::ActivateAlert:
                story.tensionLevel = motion::clamp01(story.tensionLevel + 0.35f * e.magnitude);
                break;
            case VisualEventType::CameraPush:
                camera.setTargetZoom(1.0f + 0.15f * e.magnitude);
                break;
            case VisualEventType::TimelineJump:
                story.setEra(static_cast<int>(e.magnitude));
                break;
            case VisualEventType::ConnectNodes:
                story.computeIntensity = motion::clamp01(story.computeIntensity + 0.1f);
                break;
            default:
                break;
        }
    }
}
