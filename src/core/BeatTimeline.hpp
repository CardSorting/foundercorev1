#pragma once
// Named beats trigger visual events on a schedule per scene.

#include <functional>
#include <string>
#include <vector>

class BeatTimeline {
public:
    void clear();
    void beat(const char* name, float timeSeconds);
    void reset();

    void update(float sceneTime, const std::function<void(const char*)>& onFire);

    bool fired(const char* name) const;
    bool passed(const char* name, float sceneTime) const;
    float since(const char* name, float sceneTime) const;

private:
    struct Entry {
        std::string name;
        float time = 0.0f;
        bool fired = false;
    };
    std::vector<Entry> entries_;
};
