#include "scenes/SceneAIRaceBegins.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"

SceneAIRaceBegins::SceneAIRaceBegins() : timeline_(layout::makeTimeline()) {}

void SceneAIRaceBegins::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("map_form", 0.5f);
    beats_.beat("edges_pulse", 2.5f);
    beats_.beat("timeline_stretch", 5.0f);
    beats_.beat("end_card", 7.0f);
    beats_.reset();

    institutions_ = {
        {{layout::CX, 170}, 11, palette::InstOpenAI, "OPENAI", NodeImportance::Major},
        {{70, 140}, 9, palette::InstDeepMind, "DEEPMIND", NodeImportance::Standard},
        {{200, 130}, 9, palette::InstAnthropic, "ANTHROPIC", NodeImportance::Standard},
        {{50, 220}, 9, palette::InstMeta, "META", NodeImportance::Standard},
        {{135, 240}, 9, palette::InstMicrosoft, "MSFT", NodeImportance::Standard},
        {{220, 225}, 9, palette::InstNvidia, "NVIDIA", NodeImportance::Standard},
    };

    network_.clear();
    for (size_t i = 0; i < institutions_.size(); ++i) {
        for (size_t j = i + 1; j < institutions_.size(); ++j) {
            network_.emplace_back(institutions_[i].position(), institutions_[j].position(),
                                    palette::EdgeFlow, EdgeKind::Competition);
            network_.back().setDrawProgress(0.0f);
        }
    }

    timeline_.addEvent(2015, "OPENAI", palette::InstOpenAI);
    timeline_.addEvent(2022, "CHATGPT", palette::ArchiveText);
    timeline_.addEvent(2026, "RACE", palette::CapitalGold);
    timeline_.setActiveYear(2015);
}

void SceneAIRaceBegins::update(float dt, float sceneTime, CameraRig& /*camera*/,
                               StoryState& story, CompositionGuard& /*guard*/) {
    for (auto& inst : institutions_) inst.update(dt, sceneTime);

    const float networkT = motion::smoothstep(0.5f, 3.5f, sceneTime);
    size_t idx = 0;
    for (size_t i = 0; i < institutions_.size(); ++i) {
        for (size_t j = i + 1; j < institutions_.size(); ++j) {
            network_[idx].setFrom(institutions_[i].position());
            network_[idx].setTo(institutions_[j].position());
            network_[idx].setDrawProgress(networkT);
            network_[idx].update(dt, sceneTime);
            ++idx;
        }
    }

    if (beats_.passed("timeline_stretch", sceneTime)) {
        const int year = 2015 + static_cast<int>(motion::clamp01((sceneTime - 5.0f) / 3.0f) * 11.0f);
        timeline_.setActiveYear(year);
    }
    story.lerpToward(dt, 0.55f, 0.75f, 0.5f, 0.65f);
    timeline_.update(dt, sceneTime);
}

void SceneAIRaceBegins::draw(float sceneTime, float alpha, CameraRig& /*camera*/,
                             const StoryState& /*story*/) {
    icon::drawGridBackground(sceneTime, alpha);
    icon::drawMapContour(sceneTime, alpha);

    DrawText("THE AI RACE", layout::CX - 28, layout::CAPTION_Y, 7,
             palette::WithAlpha(palette::ArchiveText, alpha));
    DrawText("BEGINS.", layout::CX - 22, layout::CAPTION_Y + 12, 7,
             palette::WithAlpha(palette::ResearchBlue, alpha));

    const float networkT = motion::smoothstep(0.5f, 3.5f, sceneTime);
    for (auto& e : network_) { e.setAlpha(alpha * networkT * 0.65f); e.draw(sceneTime); }

    for (size_t i = 0; i < institutions_.size(); ++i) {
        const float appear = motion::delayedLerp(0.0f, 1.0f, sceneTime, 0.3f + i * 0.2f, 0.5f);
        institutions_[i].setDrawProgress(appear);
        institutions_[i].setAlpha(alpha * appear);
        institutions_[i].draw(sceneTime);
    }

    if (beats_.passed("end_card", sceneTime)) {
        const float finale = motion::smoothstep(7.0f, 8.5f, sceneTime) * alpha;
        DrawRectangle(20, 360, 230, 40, palette::WithAlpha(palette::ArchiveGraphite, 0.92f * finale));
        DrawRectangleLines(20, 360, 230, 40, palette::WithAlpha(palette::ResearchBlue, finale));
        DrawText("THE MODERN AI RACE", 38, 368, 5, palette::WithAlpha(palette::ArchiveText, finale));
        DrawText("HAD BEGUN.", 38, 378, 5, palette::WithAlpha(palette::ArchiveText, finale));
        DrawText("FOUNDERCORE", 38, 390, 5, palette::WithAlpha(palette::CapitalGold, finale));
        DrawText("TECH HISTORY AS CIVILIZATION", 38, 398, 4,
                 palette::WithAlpha(palette::ArchiveMuted, finale));
    }

    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
