#pragma once
// Narration beat sheet — 60–90s pilot at 1.0x tempo (~84s core + transitions)

struct NarrationBeat {
    int sceneIndex;
    float timeSeconds;
    const char* cue;
};

inline constexpr NarrationBeat kNarrationBeats[] = {
    // Scene 0 — Cold Open (5s)
    {0, 0.0f,  "HOOK: One chatbot changed tech"},
    {0, 1.0f,  "In 2022, one chatbot forced the industry to reorganize"},
    {0, 4.0f,  "REWIND to 2015"},

    // Scene 1 — Rewind (4s)
    {1, 0.0f,  "REWIND: the present has a past"},
    {1, 2.2f,  "Lock the timeline at 2015"},

    // Scene 2 — AI Behind Walls (9s)
    {2, 0.0f,  "2015: AI lived inside the giants"},
    {2, 2.0f,  "Google, Meta, Microsoft, Amazon — contained lab nodes"},

    // Scene 3 — OpenAI Forms (9s)
    {3, 0.0f,  "OPENAI FORMS"},
    {3, 2.0f,  "Altman, Musk, Brockman, Sutskever, others"},
    {3, 5.0f,  "Why did OpenAI appear? Outside the towers."},

    // Scene 4 — Mission (8s)
    {4, 0.0f,  "THE MISSION: BUILD AGI SAFELY"},
    {4, 3.0f,  "Safety, Alignment, Humanity — shared ideals"},

    // Scene 5 — Compute (11s)
    {5, 0.0f,  "COMPUTE BECAME THE CONSTRAINT"},
    {5, 4.0f,  "GPU blocks multiply — research becomes industrial"},
    {5, 8.0f,  "Why did compute change the mission?"},

    // Scene 6 — Microsoft (9s)
    {6, 0.0f,  "2019: MICROSOFT ENTERS"},
    {6, 3.0f,  "$1B partnership — violet pipeline activates"},

    // Scene 7 — ChatGPT (11s)
    {7, 0.0f,  "NOV 2022: CHATGPT"},
    {7, 3.0f,  "White shockwave — public adoption"},
    {7, 7.0f,  "Millions of user dots — the rupture point"},

    // Scene 8 — Panic (9s)
    {8, 0.0f,  "THE INDUSTRY PANICKED"},
    {8, 3.0f,  "Capital gold floods AI nodes"},
    {8, 6.0f,  "Why did everyone panic?"},

    // Scene 9 — AI Race (9s)
    {9, 0.0f,  "THE AI RACE BEGINS"},
    {9, 5.0f,  "Timeline 2015 to 2026"},
    {9, 7.0f,  "FINALE: FOUNDERCORE — Tech history as civilization"},
};

inline constexpr int kNarrationBeatCount = sizeof(kNarrationBeats) / sizeof(kNarrationBeats[0]);

// Pacing map (seconds cumulative at 1.0x)
inline constexpr float kPacingHookEnd = 5.0f;
inline constexpr float kPacingSetupEnd = 18.0f;
inline constexpr float kPacingOpenAIEnd = 27.0f;
inline constexpr float kPacingComputeEnd = 46.0f;
inline constexpr float kPacingMicrosoftEnd = 55.0f;
inline constexpr float kPacingChatGPTEnd = 66.0f;
inline constexpr float kPacingPanicEnd = 75.0f;
inline constexpr float kPacingFinaleEnd = 84.0f;
