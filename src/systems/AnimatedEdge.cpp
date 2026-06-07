#include "systems/AnimatedEdge.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "render/Palette.hpp"
#include "render/PixelCanvas.hpp"
#include "core/Motion.hpp"
#include <cmath>

AnimatedEdge::AnimatedEdge(Vector2 from, Vector2 to, Color color, EdgeKind kind)
    : from_(from), to_(to), color_(color), kind_(kind) {}

void AnimatedEdge::update(float dt, float /*time*/) {
    dashPhase_ += dt * packetSpeed_;
}

void AnimatedEdge::draw(float time) const {
    if (alpha_ <= 0.0f || drawProgress_ <= 0.0f) return;

    const Vector2 dir = {to_.x - from_.x, to_.y - from_.y};
    const float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len < 1.0f) return;

    const Vector2 unit = {dir.x / len, dir.y / len};
    const float visibleLen = len * drawProgress_;
    Vector2 end = {from_.x + unit.x * visibleLen, from_.y + unit.y * visibleLen};

    switch (kind_) {
        case EdgeKind::Partnership:
            icon::drawPipelineSegment(from_, end, color_, 1.0f, alpha_);
            break;

        case EdgeKind::Capital: {
            DrawLineEx(from_, end, 1.0f, palette::WithAlpha(color_, 0.5f * alpha_));
            const int packets = 3;
            for (int i = 0; i < packets; ++i) {
                const float t = motion::loop(dashPhase_ + i * 0.33f, 1.0f);
                Vector2 p = {from_.x + unit.x * len * t, from_.y + unit.y * len * t};
                DrawRectangle(px::snap(p.x - 1), px::snap(p.y - 1), 3, 3,
                              palette::WithAlpha(palette::CapitalGold, alpha_));
            }
            break;
        }

        case EdgeKind::Compute: {
            DrawLineEx(from_, end, 2.0f, palette::WithAlpha(color_, 0.4f * alpha_));
            const float t = motion::loop(dashPhase_, 1.0f);
            Vector2 p = {from_.x + unit.x * len * t, from_.y + unit.y * len * t};
            DrawRectangle(px::snap(p.x - 1), px::snap(p.y - 1), 2, 2,
                          palette::WithAlpha(palette::TerminalGreen, alpha_));
            break;
        }

        case EdgeKind::Competition: {
            const float pulse = motion::pulse(time, 1.5f);
            DrawLineEx(from_, end, 1.0f, palette::WithAlpha(color_, (0.3f + pulse * 0.3f) * alpha_));
            break;
        }

        case EdgeKind::Research:
        default:
            DrawLineEx(from_, end, 1.0f, palette::WithAlpha(color_, 0.6f * alpha_));
            break;
    }
}
