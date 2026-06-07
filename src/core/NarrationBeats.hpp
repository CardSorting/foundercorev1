#pragma once
// Narration beat sheet — 60–90s pilot at 1.0x tempo (~80s core + transitions)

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

    // Scene 1 — AI Behind Walls (9s)
    {1, 0.0f,  "2015: AI lived inside the giants"},
    {1, 2.0f,  "Google, Meta, Microsoft, Amazon — contained lab nodes"},

    // Scene 2 — OpenAI Forms (9s)
    {2, 0.0f,  "OPENAI FORMS"},
    {2, 2.0f,  "Altman, Musk, Brockman, Sutskever, others"},
    {2, 5.0f,  "Why did OpenAI appear? Outside the towers."},

    // Scene 3 — Mission (8s)
    {3, 0.0f,  "THE MISSION: BUILD AGI SAFELY"},
    {3, 3.0f,  "Safety, Alignment, Humanity — shared ideals"},

    // Scene 4 — Compute (11s)
    {4, 0.0f,  "COMPUTE BECAME THE CONSTRAINT"},
    {4, 4.0f,  "GPU blocks multiply — research becomes industrial"},
    {4, 8.0f,  "Why did compute change the mission?"},

    // Scene 5 — Microsoft (9s)
    {5, 0.0f,  "2019: MICROSOFT ENTERS"},
    {5, 3.0f,  "$1B partnership — violet pipeline activates"},

    // Scene 6 — ChatGPT (11s)
    {6, 0.0f,  "NOV 2022: CHATGPT"},
    {6, 3.0f,  "White shockwave — public adoption"},
    {6, 7.0f,  "Millions of user dots — the rupture point"},

    // Scene 7 — Panic (9s)
    {7, 0.0f,  "THE INDUSTRY PANICKED"},
    {7, 3.0f,  "Capital gold floods AI nodes"},
    {7, 6.0f,  "Why did everyone panic?"},

    // Scene 8 — AI Race (9s)
    {8, 0.0f,  "THE AI RACE BEGINS"},
    {8, 5.0f,  "Timeline 2015→2026"},
    {8, 7.0f,  "FINALE: FOUNDERCORE — Tech history as civilization"},
};

inline constexpr int kNarrationBeatCount = sizeof(kNarrationBeats) / sizeof(kNarrationBeats[0]);

// Pacing map (seconds cumulative at 1.0x)
inline constexpr float kPacingHookEnd = 5.0f;
inline constexpr float kPacingSetupEnd = 14.0f;
inline constexpr float kPacingOpenAIEnd = 23.0f;
inline constexpr float kPacingComputeEnd = 42.0f;
inline constexpr float kPacingMicrosoftEnd = 51.0f;
inline constexpr float kPacingChatGPTEnd = 62.0f;
inline constexpr float kPacingPanicEnd = 71.0f;
inline constexpr float kPacingFinaleEnd = 80.0f;
