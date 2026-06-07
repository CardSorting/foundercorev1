#include "systems/AnimatedNode.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include "core/Motion.hpp"

AnimatedNode::AnimatedNode(Vector2 pos, float radius, Color color, std::string label,
                           NodeImportance importance)
    : pos_(pos), radius_(radius), color_(color), label_(std::move(label)), importance_(importance) {}

void AnimatedNode::update(float /*dt*/, float /*time*/) {}

void AnimatedNode::drawRings(float time) const {
    if (drawProgress_ <= 0.0f || alpha_ <= 0.0f) return;

    const float breathe = motion::breathe(time, pulseSpeed_);
    const int rings = (importance_ >= NodeImportance::Major) ? 3 : 2;

    for (int i = rings; i >= 1; --i) {
        const float r = radius_ * breathe + i * 4.0f;
        const float ringAlpha = 0.12f * (rings - i + 1) * drawProgress_ * alpha_;
        DrawCircleLines(px::snap(pos_.x), px::snap(pos_.y), px::snap(r),
                        palette::WithAlpha(color_, ringAlpha));
    }
}

void AnimatedNode::drawNameplate() const {
    if (label_.empty() || alpha_ <= 0.0f) return;
    placard::drawNameplate({pos_.x, pos_.y + radius_ + 6}, label_.c_str(), color_, alpha_);
}

void AnimatedNode::draw(float time) const {
    if (drawProgress_ <= 0.0f || alpha_ <= 0.0f) return;

    drawRings(time);

    const float breathe = motion::breathe(time, pulseSpeed_);
    const int r = px::snap(radius_ * breathe * drawProgress_);

    DrawCircle(px::snap(pos_.x), px::snap(pos_.y), r, palette::WithAlpha(color_, alpha_));
    DrawCircleLines(px::snap(pos_.x), px::snap(pos_.y), r + 1,
                    palette::WithAlpha(WHITE, 0.25f * alpha_ * drawProgress_));

    drawNameplate();
}
