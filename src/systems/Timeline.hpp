#pragma once
// Timeline 2015–2026 — museum exhibit cursor, event markers, scan beam.

#include "raylib.h"
#include <string>
#include <vector>

struct TimelineEvent {
    int year;
    float position; // 0..1 along bar
    std::string label;
    Color color;
};

class Timeline {
public:
    Timeline(int x, int y, int width);

    void addEvent(int year, const std::string& label, Color color);
    void setActiveYear(int year);
    void setAlpha(float a) { alpha_ = a; }

    void update(float dt, float time);
    void draw(float time) const;

    int activeYear() const { return activeYear_; }

private:
    int x_, y_, width_;
    int activeYear_ = 2015;
    float alpha_ = 1.0f;
    float scanPhase_ = 0.0f;
    std::vector<TimelineEvent> events_;
};
