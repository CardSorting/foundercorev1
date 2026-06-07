#include "systems/Timeline.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "render/Palette.hpp"
#include "core/Motion.hpp"
#include <cstdio>

Timeline::Timeline(int x, int y, int width) : x_(x), y_(y), width_(width) {}

void Timeline::addEvent(int year, const std::string& label, Color color) {
    const float pos = (year - 2015) / 11.0f;
    events_.push_back({year, pos, label, color});
}

void Timeline::setActiveYear(int year) {
    activeYear_ = year;
}

void Timeline::update(float dt, float /*time*/) {
    scanPhase_ += dt * 0.25f;
}

void Timeline::draw(float time) const {
    if (alpha_ <= 0.0f) return;

    // Bar
    DrawLine(x_, y_, x_ + width_, y_, palette::WithAlpha(palette::ArchiveMuted, 0.5f * alpha_));

    // Year ticks 2015–2026
    for (int year = 2015; year <= 2026; year += 2) {
        const float t = (year - 2015) / 11.0f;
        const int tx = x_ + static_cast<int>(t * width_);
        const bool active = (year == activeYear_);
        icon::drawTimelineTick({static_cast<float>(tx), static_cast<float>(y_)}, active, time);

        if (year % 4 == 3 || year == 2015) {
            char buf[8];
            std::snprintf(buf, sizeof(buf), "%d", year);
            DrawText(buf, tx - 8, y_ + 8, 5,
                     palette::WithAlpha(active ? palette::ArchiveText : palette::ArchiveMuted,
                                        alpha_));
        }
    }

    // Event markers
    for (const auto& ev : events_) {
        const int mx = x_ + static_cast<int>(ev.position * width_);
        const bool isActive = (ev.year == activeYear_);
        DrawCircle(mx, y_, isActive ? 4 : 2,
                   palette::WithAlpha(ev.color, (isActive ? 1.0f : 0.5f) * alpha_));
        if (isActive && !ev.label.empty()) {
            const int lw = MeasureText(ev.label.c_str(), 6);
            DrawText(ev.label.c_str(), mx - lw / 2, y_ - 14, 6,
                     palette::WithAlpha(palette::ArchiveText, alpha_));
        }
    }

    // Scanning cursor beam
    const float scanT = motion::loop(scanPhase_, 1.0f);
    const int sx = x_ + static_cast<int>(scanT * width_);
    DrawLine(sx, y_ - 12, sx, y_ + 12, palette::WithAlpha(palette::ResearchBlue, 0.3f * alpha_));
}
