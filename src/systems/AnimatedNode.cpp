#include "systems/AnimatedNode.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include "core/Motion.hpp"
#include <cmath>
#include <cstring>

namespace {

bool labelIs(const std::string& label, const char* value) {
    return std::strcmp(label.c_str(), value) == 0;
}

void drawPixelNodeBody(Vector2 pos, int r, Color color, const std::string& label,
                       NodeImportance importance, float time, float alpha) {
    const int x = px::snap(pos.x);
    const int y = px::snap(pos.y);
    const bool openai = labelIs(label, "OPENAI");
    const bool msft = labelIs(label, "MSFT");
    const bool nvidia = labelIs(label, "NVIDIA");
    const bool meta = labelIs(label, "META");
    const bool anthropic = labelIs(label, "ANTHROPIC");
    const bool deepmind = labelIs(label, "DEEPMIND");

    const float pulse = motion::pulse(time, 0.85f);
    const Color core = palette::WithAlpha(color, alpha);
    const Color dim = palette::WithAlpha(palette::Lerp(color, palette::ArchiveDark, 0.38f), 0.78f * alpha);

    if (openai) {
        DrawCircle(x, y, r, dim);
        DrawCircleLines(x, y, r + 2, palette::WithAlpha(color, 0.58f * alpha));
        for (int i = 0; i < 6; ++i) {
            const float a = time * 0.22f + i * 1.0471976f;
            const int ax = x + px::snap(std::cos(a) * (r + 4));
            const int ay = y + px::snap(std::sin(a) * (r + 4));
            DrawRectangle(ax - 1, ay - 1, 3, 3, palette::WithAlpha(color, (0.45f + pulse * 0.28f) * alpha));
            DrawLine(x, y, ax, ay, palette::WithAlpha(color, 0.16f * alpha));
        }
        DrawRectangle(x - 2, y - 2, 5, 5, palette::WithAlpha(palette::ArchiveText, 0.72f * alpha));
        return;
    }

    if (msft) {
        DrawRectangle(x - r, y - r, r - 1, r - 1, dim);
        DrawRectangle(x + 1, y - r, r - 1, r - 1, palette::WithAlpha(color, 0.75f * alpha));
        DrawRectangle(x - r, y + 1, r - 1, r - 1, palette::WithAlpha(color, 0.58f * alpha));
        DrawRectangle(x + 1, y + 1, r - 1, r - 1, dim);
    } else if (nvidia) {
        DrawRectangle(x - r - 1, y - r, r * 2 + 2, r * 2, dim);
        for (int row = -r + 3; row < r; row += 5) {
            DrawRectangle(x - r + 3, y + row, r * 2 - 6, 2,
                          palette::WithAlpha(palette::ComputeGreen, (0.28f + pulse * 0.28f) * alpha));
        }
    } else if (meta) {
        DrawCircleLines(x - r / 2, y, r, palette::WithAlpha(color, 0.62f * alpha));
        DrawCircleLines(x + r / 2, y, r, palette::WithAlpha(color, 0.62f * alpha));
        DrawCircle(x, y, r / 2, dim);
    } else if (anthropic) {
        DrawRectangle(x - r, y - r, r * 2, r * 2, dim);
        DrawRectangle(x - r + 3, y - r + 3, r * 2 - 6, r * 2 - 6,
                      palette::WithAlpha(color, 0.45f * alpha));
    } else if (deepmind) {
        DrawCircle(x, y, r, dim);
        DrawCircleLines(x, y, r + 3, palette::WithAlpha(color, 0.42f * alpha));
        DrawRectangle(x - r, y, r * 2, 1, palette::WithAlpha(color, 0.38f * alpha));
        DrawRectangle(x, y - r, 1, r * 2, palette::WithAlpha(color, 0.30f * alpha));
    } else {
        DrawCircle(x, y, r, core);
    }

    DrawRectangle(x - r - 2, y - 1, 4, 2, palette::WithAlpha(palette::ArchiveText, 0.22f * alpha));
    DrawRectangle(x + r - 2, y - 1, 4, 2, palette::WithAlpha(palette::ArchiveText, 0.22f * alpha));
    if (importance >= NodeImportance::Major) {
        DrawCircleLines(x, y, r + 2, palette::WithAlpha(WHITE, 0.20f * alpha));
    }
}

} // namespace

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

    drawPixelNodeBody(pos_, r, color_, label_, importance_, time, alpha_ * drawProgress_);

    drawNameplate();
}
