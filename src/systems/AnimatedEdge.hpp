#pragma once

#include "raylib.h"

enum class EdgeKind {
    Research,    // thin cyan link
    Compute,     // green signal path
    Capital,     // gold flowing packets
    Partnership, // thick stable pipe
    Competition  // pulsing network edge
};

class AnimatedEdge {
public:
    AnimatedEdge(Vector2 from, Vector2 to, Color color, EdgeKind kind = EdgeKind::Research);

    void setFrom(Vector2 p) { from_ = p; }
    void setTo(Vector2 p) { to_ = p; }
    void setColor(Color c) { color_ = c; }
    void setAlpha(float a) { alpha_ = a; }
    void setDrawProgress(float p) { drawProgress_ = p; }
    void setPacketSpeed(float s) { packetSpeed_ = s; }

    void update(float dt, float time);
    void draw(float time) const;

private:
    Vector2 from_;
    Vector2 to_;
    Color color_;
    EdgeKind kind_;
    float alpha_ = 1.0f;
    float drawProgress_ = 1.0f;
    float packetSpeed_ = 1.0f;
    float dashPhase_ = 0.0f;
};
