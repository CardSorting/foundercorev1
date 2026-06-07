#include "core/StoryState.hpp"
#include "core/Motion.hpp"

void StoryState::resetForScene(int sceneIndex) {
    currentEra = 2015;
    activeInstitution = "SYSTEM";
    activeConcept = "TIMELINE";
    tensionLevel = 0.08f;
    adoptionLevel = 0.05f;
    capitalIntensity = 0.06f;
    computeIntensity = 0.08f;

    switch (sceneIndex) {
        case 0: // cold open
            currentEra = 2022;
            tensionLevel = 0.9f;
            adoptionLevel = 0.8f;
            capitalIntensity = 0.9f;
            computeIntensity = 0.5f;
            activeInstitution = "INDUSTRY";
            activeConcept = "PANIC";
            break;
        case 1:
            currentEra = 2022;
            tensionLevel = 0.22f;
            adoptionLevel = 0.18f;
            capitalIntensity = 0.12f;
            computeIntensity = 0.12f;
            activeInstitution = "TIMELINE";
            activeConcept = "REWIND";
            break;
        case 2:
            currentEra = 2015;
            tensionLevel = 0.1f;
            adoptionLevel = 0.05f;
            capitalIntensity = 0.1f;
            computeIntensity = 0.15f;
            activeInstitution = "GIANTS";
            activeConcept = "CONTAINED";
            break;
        case 3:
            currentEra = 2015;
            tensionLevel = 0.15f;
            activeInstitution = "OPENAI";
            activeConcept = "FOUNDING";
            break;
        case 4:
            currentEra = 2016;
            activeInstitution = "OPENAI";
            activeConcept = "MISSION";
            break;
        case 5:
            currentEra = 2018;
            activeInstitution = "OPENAI";
            computeIntensity = 0.3f;
            activeConcept = "COMPUTE";
            break;
        case 6:
            currentEra = 2019;
            activeInstitution = "MICROSOFT";
            activeConcept = "ALLIANCE";
            break;
        case 7:
            currentEra = 2022;
            adoptionLevel = 0.2f;
            activeInstitution = "OPENAI";
            activeConcept = "CHATGPT";
            break;
        case 8:
            currentEra = 2023;
            activeInstitution = "INDUSTRY";
            tensionLevel = 0.85f;
            capitalIntensity = 0.95f;
            activeConcept = "PANIC";
            break;
        case 9:
            currentEra = 2026;
            activeInstitution = "ECOSYSTEM";
            tensionLevel = 0.5f;
            adoptionLevel = 0.7f;
            activeConcept = "RACE";
            break;
        default:
            break;
    }
}

void StoryState::lerpToward(float dt, float targetTension, float targetAdoption,
                            float targetCapital, float targetCompute, float speed) {
    const float k = motion::clamp01(dt * speed);
    tensionLevel = motion::lerp(tensionLevel, targetTension, k);
    adoptionLevel = motion::lerp(adoptionLevel, targetAdoption, k);
    capitalIntensity = motion::lerp(capitalIntensity, targetCapital, k);
    computeIntensity = motion::lerp(computeIntensity, targetCompute, k);
}
