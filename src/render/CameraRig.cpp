#include "render/CameraRig.hpp"
#include "core/Motion.hpp"

void CameraRig::snapTo(float zoom, Vector2 offset) {
    zoom_ = targetZoom_ = zoom;
    offset_ = targetOffset_ = offset;
}

void CameraRig::update(float dt) {
    const float speed = 3.0f;
    zoom_ = motion::lerp(zoom_, targetZoom_, dt * speed);
    offset_.x = motion::lerp(offset_.x, targetOffset_.x, dt * speed);
    offset_.y = motion::lerp(offset_.y, targetOffset_.y, dt * speed);
}

Vector2 CameraRig::apply(Vector2 p) const {
    const float cx = px::VW * 0.5f;
    const float cy = px::VH * 0.5f;
    return px::v(
        cx + (p.x - cx) * zoom_ + offset_.x,
        cy + (p.y - cy) * zoom_ + offset_.y
    );
}
