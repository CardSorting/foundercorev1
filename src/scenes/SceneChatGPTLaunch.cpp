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
    : openAI_({layout::CX, layout::FOCAL_Y - 40}, 14, palette::InstOpenAI, "OPENAI", NodeImportance::Major)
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
        const float row = static_cast<float>(i / 14) * 9.0f;
        userDots_.push_back({layout::CX + col, 344.0f - row});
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
    civ::drawSignalRain(18, layout::CENTER_Y + 8, 234, layout::CENTER_H - 16, 40,
                        palette::ArchiveText, sceneTime, alpha * story.adoptionLevel);
    civ::drawCenterReticle(sceneTime, palette::ArchiveText, alpha);
    civ::drawImpactFlash(sceneTime, 3.5f, palette::ArchiveText, alpha);

    openAI_.setAlpha(alpha * motion::smoothstep(2.5f, 4.0f, sceneTime));
    openAI_.draw(sceneTime);

    const Rectangle chat = {34, 128, 202, 148};
    const char* prompt = "Explain quantum computing";
    const int chars = beats_.passed("prompt_type", sceneTime)
        ? static_cast<int>(motion::clamp01((sceneTime - 0.8f) / 1.5f) * 25) : 0;
    icon::drawChatWindow(chat, prompt, chars, motion::pulse(sceneTime, 1.5f), alpha);
    icon::drawTokenStream(chat, motion::smoothstep(2.6f, 4.3f, sceneTime),
                          palette::TerminalWhite, sceneTime, alpha);

    if (beats_.passed("shockwave", sceneTime)) {
        const float shockT = motion::clamp01((sceneTime - 3.5f) / 2.0f);
        icon::drawShockwave(camera.apply(layout::focal()), 15.0f + shockT * 100.0f,
                            palette::ArchiveText, alpha * (1.0f - shockT * 0.6f) * story.adoptionLevel);
    }

    const float burstT = motion::easeOutBack(motion::clamp01((sceneTime - 3.0f) / 1.0f));
    for (const auto& b : bursts_) {
        Vector2 c = camera.apply({layout::CX, layout::FOCAL_Y});
        Vector2 pos = {c.x + b.dir.x * 58.0f * burstT, c.y + b.dir.y * 86.0f * burstT};
        icon::drawDoctrineCard(pos, b.label, palette::InstOpenAI, alpha * burstT);
    }

    if (beats_.passed("user_rings", sceneTime)) {
        for (size_t i = 0; i < userDots_.size(); ++i) {
            const float wave = motion::smoothstep(6.0f + i * 0.02f, 7.5f + i * 0.02f, sceneTime);
            Vector2 p = userDots_[i];
            p.y -= motion::clamp01((sceneTime - 6.0f) / 3.0f) * 28.0f;
            icon::drawUserDot(camera.apply(p), palette::InstOpenAI, alpha * wave);
        }
    }

    civ::drawAdoptionCounter(50, 288, 170, story.adoptionLevel, palette::ArchiveText,
                             sceneTime, alpha * motion::smoothstep(3.5f, 4.5f, sceneTime));
    DrawText("ADOPTION SHOCK", layout::CX - 46, 300, 6,
             palette::WithAlpha(palette::ArchiveText,
                                alpha * motion::smoothstep(3.5f, 4.7f, sceneTime)));

    civ::drawEditorialFrame({"2022", "CHATGPT GOES PUBLIC.", "THE PUBLIC FINALLY FELT IT.",
                             "ADOPTION ENGINE", "PROMPT / RESPONSE / SHOCKWAVE",
                             "MASS INTERFACE IGNITION", palette::TerminalWhite, 7, 5},
                            story, sceneTime, alpha);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
