#pragma once

#include "raylib.h"
#include "systems/PrimitiveIcon.hpp"
#include <string>

enum class NodeImportance { Minor, Standard, Major, Institution };

// Animated institutional node — research rings, nameplate, line-draw reveal
class AnimatedNode {
public:
    AnimatedNode() = default;
    AnimatedNode(Vector2 pos, float radius, Color color, std::string label,
                 NodeImportance importance = NodeImportance::Standard);

    void setPosition(Vector2 p) { pos_ = p; }
    void setRadius(float r) { radius_ = r; }
    void setColor(Color c) { color_ = c; }
    void setLabel(std::string l) { label_ = std::move(l); }
    void setAlpha(float a) { alpha_ = a; }
    void setDrawProgress(float p) { drawProgress_ = p; }
    void setPulseSpeed(float s) { pulseSpeed_ = s; }
    void setEvolution(icon::OpenAIEvolution e) { evolution_ = e; }

    Vector2 position() const { return pos_; }
    float radius() const { return radius_; }
    float alpha() const { return alpha_; }

    void update(float dt, float time);
    void draw(float time) const;
    void drawRings(float time) const;
    void drawNameplate() const;

private:
    Vector2 pos_{0, 0};
    float radius_ = 8.0f;
    Color color_ = WHITE;
    std::string label_;
    NodeImportance importance_ = NodeImportance::Standard;
    icon::OpenAIEvolution evolution_ = icon::OpenAIEvolution::Research;
    float pulseSpeed_ = 0.8f;
    float alpha_ = 1.0f;
    float drawProgress_ = 1.0f;
};
