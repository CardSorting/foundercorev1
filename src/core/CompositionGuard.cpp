#include "core/CompositionGuard.hpp"
#include <cmath>

void CompositionGuard::reset() { labelsUsed_ = 0; }

bool CompositionGuard::requestLabel() {
    if (labelsUsed_ >= kMaxLabelsPerScene) return false;
    labelsUsed_++;
    return true;
}

bool CompositionGuard::canSpawn(int currentCount, int maxCount) const {
    return currentCount < maxCount;
}

Vector2 CompositionGuard::clusterPos(Vector2 center, int index, int clusterSize, float spacing) const {
    const int cols = (clusterSize <= 4) ? 2 : 3;
    const int row = index / cols;
    const int col = index % cols;
    const float ox = (col - (cols - 1) * 0.5f) * spacing;
    const float oy = row * spacing * 0.8f;
    return {center.x + ox, center.y + oy};
}

bool CompositionGuard::checkSpacing(Vector2 a, Vector2 b, float minDist) const {
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    return (dx * dx + dy * dy) >= minDist * minDist;
}
