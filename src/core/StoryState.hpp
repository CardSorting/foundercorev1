#pragma once
// Procedural story state — visuals derive from these levels, not hand-placed spaghetti.

struct StoryState {
    int currentEra = 2022;
    const char* activeInstitution = nullptr;
    const char* activeConcept = nullptr;

    float tensionLevel = 0.0f;      // 0 calm → 1 panic
    float adoptionLevel = 0.0f;     // 0 niche → 1 mass public
    float capitalIntensity = 0.0f;  // gold flow strength
    float computeIntensity = 0.0f;  // GPU/infrastructure pressure

    void setEra(int year) { currentEra = year; }
    void resetForScene(int sceneIndex);

    void lerpToward(float dt, float targetTension, float targetAdoption,
                    float targetCapital, float targetCompute, float speed = 4.0f);
};
