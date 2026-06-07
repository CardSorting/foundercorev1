#pragma once
// Procedural motion grammar — no keyframe animation.

#include <cmath>
#include <algorithm>

namespace motion {

inline float clamp01(float t) { return std::clamp(t, 0.0f, 1.0f); }

inline float easeInOutCubic(float t) {
    t = clamp01(t);
    return t < 0.5f ? 4.0f * t * t * t : 1.0f - std::pow(-2.0f * t + 2.0f, 3.0f) / 2.0f;
}

inline float easeOutBack(float t) {
    t = clamp01(t);
    const float c1 = 1.70158f;
    const float c3 = c1 + 1.0f;
    return 1.0f + c3 * std::pow(t - 1.0f, 3.0f) + c1 * std::pow(t - 1.0f, 2.0f);
}

inline float easeOutCubic(float t) {
    t = clamp01(t);
    return 1.0f - std::pow(1.0f - t, 3.0f);
}

inline float smoothstep(float e0, float e1, float x) {
    const float t = clamp01((x - e0) / (e1 - e0));
    return t * t * (3.0f - 2.0f * t);
}

inline float pingPong(float time, float period) {
    if (period <= 0.0f) return 0.0f;
    const float x = std::fmod(time, period) / period;
    return x < 0.5f ? x * 2.0f : 2.0f - x * 2.0f;
}

inline float pulse(float time, float speed = 1.0f) {
    return 0.5f + 0.5f * std::sin(time * speed * 6.2831853f);
}

inline float breathe(float time, float speed = 0.6f) {
    return 0.92f + 0.08f * pulse(time, speed);
}

inline float lerp(float a, float b, float t) {
    return a + (b - a) * clamp01(t);
}

// delayedLerp — value stays at `from` until delay, then eases to `to`
inline float delayedLerp(float from, float to, float time, float delay, float duration) {
    if (time < delay) return from;
    const float t = clamp01((time - delay) / duration);
    return lerp(from, to, easeInOutCubic(t));
}

inline float loop(float time, float period) {
    if (period <= 0.0f) return 0.0f;
    return std::fmod(time, period) / period;
}

} // namespace motion
