#pragma once
// Global tempo — preview 1.0, export 1.0, rapid prototype 2.0. Fixed export stays deterministic.

class TempoController {
public:
    void setSpeed(float s) { speed_ = s; }
    float speed() const { return speed_; }

    float scaleDt(float dt) const { return dt * speed_; }
    float scaleDuration(float d) const { return d / speed_; }

    static TempoController preview() { TempoController t; t.setSpeed(1.0f); return t; }
    static TempoController exportMode() { TempoController t; t.setSpeed(1.0f); return t; }
    static TempoController rapidPrototype() { TempoController t; t.setSpeed(2.0f); return t; }

private:
    float speed_ = 1.0f;
};
