#include "core/BeatTimeline.hpp"
#include <cstring>

void BeatTimeline::clear() { entries_.clear(); }

void BeatTimeline::beat(const char* name, float timeSeconds) {
    entries_.push_back({name ? name : "", timeSeconds, false});
}

void BeatTimeline::reset() {
    for (auto& e : entries_) e.fired = false;
}

void BeatTimeline::update(float sceneTime, const std::function<void(const char*)>& onFire) {
    for (auto& e : entries_) {
        if (!e.fired && sceneTime >= e.time) {
            e.fired = true;
            if (onFire) onFire(e.name.c_str());
        }
    }
}

bool BeatTimeline::fired(const char* name) const {
    for (const auto& e : entries_) {
        if (e.name == name) return e.fired;
    }
    return false;
}

bool BeatTimeline::passed(const char* name, float sceneTime) const {
    for (const auto& e : entries_) {
        if (e.name == name) return sceneTime >= e.time;
    }
    return false;
}

float BeatTimeline::since(const char* name, float sceneTime) const {
    for (const auto& e : entries_) {
        if (e.name == name) return sceneTime - e.time;
    }
    return 0.0f;
}
