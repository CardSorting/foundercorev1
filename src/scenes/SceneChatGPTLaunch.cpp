#include "scenes/SceneChatGPTLaunch.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "render/CameraRig.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"
#include <cstdlib>

SceneChatGPTLaunch::SceneChatGPTLaunch() : timeline_(layout::makeTimeline()) {}

void SceneChatGPTLaunch::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("prompt_type", 0.8f);
    beats_.beat("response_burst", 3.0f);
    beats_.beat("shockwave", 3.5f);
    beats_.beat("user_rings", 6.0f);
    beats_.reset();

    events_.clear();
    events_.push({VisualEventType::TriggerShockwave, 3.5f, layout::focal(), {}, palette::ArchiveText, "", 1.2f});
    events_.push({VisualEventType::CameraPush, 6.0f, {}, {}, WHITE, "", 0.8f});

    bursts_ = {
        {{0.0f, -1.0f}, "CODE"}, {{0.87f, -0.5f}, "ESSAY"}, {{0.87f, 0.5f}, "WORK"},
        {{0.0f, 1.0f}, "BIZ"}, {{-0.87f, 0.5f}, "RESEARCH"}, {{-0.87f, -0.5f}, "AUTO"},
    };
    userDots_.clear();
    for (int i = 0; i < 120; ++i) {
        userDots_.push_back({static_cast<float>(std::rand() % px::VW), static_cast<float>(std::rand() % px::VH)});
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
    timeline_.update(dt, sceneTime);
}

void SceneChatGPTLaunch::draw(float sceneTime, float alpha, CameraRig& camera,
                              const StoryState& story) {
    icon::drawGridBackground(sceneTime, alpha);

    DrawText("NOV 2022: CHATGPT", layout::CX - 48, layout::CAPTION_Y, 6,
             palette::WithAlpha(palette::ArchiveText, alpha));

    const Rectangle chat = {55, layout::FOCAL_Y - 30, 160, 44};
    const char* prompt = "Explain quantum computing";
    const int chars = beats_.passed("prompt_type", sceneTime)
        ? static_cast<int>(motion::clamp01((sceneTime - 0.8f) / 1.5f) * 25) : 0;
    icon::drawChatWindow(chat, prompt, chars, motion::pulse(sceneTime, 1.5f), alpha);

    if (beats_.passed("shockwave", sceneTime)) {
        const float shockT = motion::clamp01((sceneTime - 3.5f) / 2.0f);
        icon::drawShockwave(camera.apply(layout::focal()), 15.0f + shockT * 100.0f,
                            palette::ArchiveText, alpha * (1.0f - shockT * 0.6f) * story.adoptionLevel);
    }

    const float burstT = motion::easeOutBack(motion::clamp01((sceneTime - 3.0f) / 1.0f));
    for (const auto& b : bursts_) {
        Vector2 c = camera.apply({layout::CX, layout::FOCAL_Y});
        Vector2 pos = {c.x + b.dir.x * 55.0f * burstT, c.y + b.dir.y * 35.0f * burstT};
        icon::drawDoctrineCard(pos, b.label, palette::InstOpenAI, alpha * burstT);
    }

    if (beats_.passed("user_rings", sceneTime)) {
        for (size_t i = 0; i < userDots_.size(); ++i) {
            const float wave = motion::smoothstep(6.0f + i * 0.02f, 7.5f + i * 0.02f, sceneTime);
            icon::drawUserDot(camera.apply(userDots_[i]), palette::InstOpenAI, alpha * wave);
        }
    }

    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
