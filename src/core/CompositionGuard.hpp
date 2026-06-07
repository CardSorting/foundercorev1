#pragma once
// Keeps frames readable — label caps, spacing, clustered spawns.

#include "raylib.h"

class CompositionGuard {
public:
    void reset();

    bool requestLabel();
    bool canSpawn(int currentCount, int maxCount) const;

    Vector2 clusterPos(Vector2 center, int index, int clusterSize, float spacing) const;
    bool checkSpacing(Vector2 a, Vector2 b, float minDist) const;

    int labelsUsed() const { return labelsUsed_; }

private:
    int labelsUsed_ = 0;
    static constexpr int kMaxLabelsPerScene = 3;
};
