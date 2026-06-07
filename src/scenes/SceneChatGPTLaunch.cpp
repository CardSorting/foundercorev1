#include "scenes/SceneChatGPTLaunch.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/CivilizationOS.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "render/CameraRig.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"
#include <cstdlib>

SceneChatGPTLaunch::SceneChatGPTLaunch()
    : openAI_({layout::CX(), layout::FOCAL_Y() - 40}, 14, palette::InstOpenAI, "OPENAI", NodeImportance::Major)
    , timeline_(layout::makeTimeline()) {
    openAI_.setEvolution(icon::OpenAIEvolution::ChatGPT);
}

void SceneChatGPTLaunch::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("prompt_type", 0.8f);
    beats_.beat("terminal_glow", 2.0f);
    beats_.beat("response_burst", 3.2f);
    beats_.beat("shockwave", 3.8f);
    beats_.beat("adoption_spike", 5.2f);
    beats_.beat("user_rings", 6.5f);
    beats_.beat("global_burn", 8.5f);
    beats_.reset();

    events_.clear();
    events_.push({VisualEventType::TriggerShockwave, 3.5f, layout::focal(), {}, palette::ArchiveText, "", 1.2f});
    events_.push({VisualEventType::CameraPush, 6.0f, {}, {}, WHITE, "", 0.8f});

    bursts_ = {
        {{0.0f, -1.0f}, "CODE"}, {{0.45f, -0.75f}, "ESSAY"}, {{0.45f, 0.85f}, "WORK"},
        {{0.0f, 1.0f}, "BIZ"}, {{-0.45f, 0.85f}, "RESEARCH"}, {{-0.45f, -0.75f}, "AUTO"},
    };
    userDots_.clear();
    for (int i = 0; i < 170; ++i) {
        const float col = static_cast<float>((i * 37) % 146) - 73.0f;
        const float row = static_cast<float>(i / 14) * 4.5f;
        userDots_.push_back({(float)layout::CX() + col, 172.0f - row});
    }
    timeline_.addEvent(2022, "CHATGPT", palette::InstOpenAI);
    timeline_.setActiveYear(2022);
}

void SceneChatGPTLaunch::update(float dt, float sceneTime, CameraRig& camera,
                               StoryState& story, CompositionGuard& /*guard*/) {
    events_.process(sceneTime, story, camera);
    if (beats_.passed("user_rings", sceneTime)) {
        camera.setTargetZoom(0.78f);
    } else {
        camera.setTargetZoom(1.0f);
    }
    story.lerpToward(dt, 0.3f, 0.9f, 0.3f, 0.5f, 5.0f);
    openAI_.update(dt, sceneTime);
    timeline_.update(dt, sceneTime);
}

void SceneChatGPTLaunch::draw(float sceneTime, float alpha, CameraRig& camera,
                              const StoryState& story) {
    civ::drawBackdrop(sceneTime, alpha, 5, palette::ArchiveText);
    
    // Planetary Signal Rain - Civilizational Ignition
    civ::drawSignalRain(12, layout::CENTER_TOP() + 12, 296, layout::CENTER_H() - 24, 60,
                        palette::TerminalWhite, sceneTime, alpha * story.adoptionLevel);
    
    civ::drawCenterReticle(sceneTime, palette::TerminalWhite, alpha);
    
    // Impact Flash - The Ignition Moment
    civ::drawImpactFlash(sceneTime, 3.8f, palette::TerminalWhite, alpha);

    openAI_.setAlpha(alpha * motion::smoothstep(2.0f, 4.0f, sceneTime));
    openAI_.draw(sceneTime);

    const Rectangle chat = {40, 64, 240, 74};
    const char* prompt = "SYSTEM_INIT: AGI_GOAL_SET";
    const int chars = beats_.passed("prompt_type", sceneTime)
        ? static_cast<int>(motion::clamp01((sceneTime - 0.8f) / 1.2f) * 25) : 0;
    
    icon::drawChatWindow(chat, prompt, chars, motion::pulse(sceneTime, 1.2f), sceneTime, alpha);
    
    // Adoption Shockwave - History Bending
    icon::drawTokenStream(chat, motion::smoothstep(3.5f, 5.0f, sceneTime),
                          palette::TerminalGreen, sceneTime, alpha);

    if (beats_.passed("shockwave", sceneTime)) {
        const float shockT = motion::clamp01((sceneTime - 3.8f) / 2.5f);
        icon::drawShockwave(camera.apply(layout::focal()), 20.0f + shockT * 180.0f,
                            palette::TerminalWhite, alpha * (1.0f - shockT) * story.adoptionLevel);
    }

    const float burstT = motion::easeOutBack(motion::clamp01((sceneTime - 3.0f) / 1.0f));
    for (const auto& b : bursts_) {
        Vector2 c = camera.apply({layout::CX(), layout::FOCAL_Y()});
        Vector2 pos = {c.x + b.dir.x * 64.0f * burstT, c.y + b.dir.y * 92.0f * burstT};
        icon::drawDoctrineCard(pos, b.label, palette::InstOpenAI, alpha * burstT);
    }

    if (beats_.passed("user_rings", sceneTime)) {
        for (size_t i = 0; i < userDots_.size(); ++i) {
            const float userA = motion::delayedLerp(0.0f, 1.0f, sceneTime, 6.5f + i * 0.01f, 0.5f);
            Vector2 p = userDots_[i];
            p.y -= motion::clamp01((sceneTime - 6.5f) / 4.0f) * 40.0f;
            icon::drawUserDot(camera.apply(p), palette::TerminalWhite, alpha * userA);
        }
    }

    civ::drawEditorialFrame({"2022", "CHATGPT IGNITES.", "HISTORY BENDS HERE.",
                             "MISSION_OS", "ADOPTION_SHOCKWAVE",
                             "MASS_INTERFACE_ACTIVE", palette::TerminalWhite, 7, 5},
                            story, sceneTime, alpha);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
