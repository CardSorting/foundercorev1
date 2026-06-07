#include "scenes/SceneAIRaceBegins.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/CivilizationOS.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"

SceneAIRaceBegins::SceneAIRaceBegins() : timeline_(layout::makeTimeline()) {}

void SceneAIRaceBegins::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("map_form", 0.5f);
    beats_.beat("nexus_pulse", 1.5f);
    beats_.beat("edges_pulse", 2.8f);
    beats_.beat("sector_labels", 4.0f);
    beats_.beat("timeline_stretch", 5.5f);
    beats_.beat("civilization_lock", 7.5f);
    beats_.beat("end_card", 9.0f);
    beats_.reset();

    institutions_ = {
        {{(float)layout::CX(), 70}, 12, palette::InstOpenAI, "OPENAI", NodeImportance::Major},
        {{layout::CX() - 46.0f, 102}, 9, palette::InstDeepMind, "DEEPMIND", NodeImportance::Standard},
        {{layout::CX() + 46.0f, 102}, 9, palette::InstAnthropic, "ANTHROPIC", NodeImportance::Standard},
        {{layout::CX() - 58.0f, 138}, 9, palette::InstMeta, "META", NodeImportance::Standard},
        {{layout::CX(), 150}, 9, palette::InstMicrosoft, "MSFT", NodeImportance::Standard},
        {{layout::CX() + 58.0f, 138}, 9, palette::InstNvidia, "NVIDIA", NodeImportance::Standard},
    };
    institutions_[0].setEvolution(icon::OpenAIEvolution::Nexus);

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
                             const StoryState& story) {
    civ::drawBackdrop(sceneTime, alpha, 4, palette::ResearchBlue);
    icon::drawMapContour(sceneTime, alpha * 0.35f);
    
    // Command Map Strategic Framing
    DrawRectangleLines(10, 10, px::VW - 20, px::VH - 20, palette::WithAlpha(palette::ResearchBlue, 0.12f * alpha));
    for (int i = 0; i < 4; i++) {
        const int cornerX = (i % 2) ? px::VW - 34 : 14;
        const int cornerY = (i / 2) ? px::VH - 34 : 14;
        DrawRectangle(cornerX, cornerY, 24, 2, palette::WithAlpha(palette::ResearchBlue, 0.45f * alpha));
        DrawRectangle(cornerX, cornerY, 2, 24, palette::WithAlpha(palette::ResearchBlue, 0.45f * alpha));
    }

    civ::drawCenterReticle(sceneTime, palette::ResearchBlue, alpha);
    
    // Global Nervous System - Infrastructure Flow
    civ::drawSignalRain(16, layout::CENTER_TOP() + 16, 288, layout::CENTER_H() - 32, 32,
                        palette::ResearchBlue, sceneTime, alpha * 0.4f);

    const float networkT = motion::smoothstep(0.5f, 3.5f, sceneTime);
    for (auto& e : network_) { 
        e.setAlpha(alpha * networkT * 0.75f); 
        e.draw(sceneTime); 
    }

    for (size_t i = 0; i < institutions_.size(); ++i) {
        const float appear = motion::delayedLerp(0.0f, 1.0f, sceneTime, 0.3f + i * 0.2f, 0.5f);
        institutions_[i].setDrawProgress(appear);
        institutions_[i].setAlpha(alpha * appear);
        institutions_[i].draw(sceneTime);
        
        // Institutional Lock-in Telemetry
        if (appear > 0.82f) {
            char meta[32];
            std::snprintf(meta, sizeof(meta), "STRAT_NODE_%02X", (int)i * 13);
            DrawText(meta, institutions_[i].position().x + 14, institutions_[i].position().y - 5, 4, 
                     palette::WithAlpha(palette::ArchiveMuted, 0.55f * alpha));
        }
    }

    if (beats_.passed("edges_pulse", sceneTime)) {
        icon::drawMachineLabel(30, 59, "CIVILIZATION_REORGANIZE", palette::ResearchBlue,
                               alpha * motion::smoothstep(2.5f, 3.5f, sceneTime));
        icon::drawMachineLabel(layout::CX() + 4, 164, "HISTORICAL_AXIS", palette::ComputeGreen,
                               alpha * motion::smoothstep(3.0f, 4.0f, sceneTime));
    }

    if (beats_.passed("end_card", sceneTime)) {
        const float finale = motion::smoothstep(9.0f, 10.5f, sceneTime) * alpha;
        DrawRectangle(18, 152, 284, 46, palette::WithAlpha(palette::ArchiveDark, 0.96f * finale));
        DrawRectangleLines(18, 152, 284, 46, palette::WithAlpha(palette::ResearchBlue, finale));
        
        DrawText("THE MODERN AI RACE", 36, 162, 6, palette::WithAlpha(palette::ArchiveText, finale));
        DrawText("REDEFINED CIVILIZATION.", 36, 175, 6, palette::WithAlpha(palette::ArchiveText, finale));
        DrawText("FOUNDERCORE // HISTORICAL_OS", 36, 188, 4,
                 palette::WithAlpha(palette::ArchiveMuted, finale));
    }

    civ::drawEditorialFrame({"2026", "THE AI RACE MAP.", "HISTORY HAS STABILIZED.",
                             "COMMAND_OS", "CIVILIZATION_LOCK",
                             "LIVING_RECORDS_ACTIVE", palette::ResearchBlue, 9, 4},
                            story, sceneTime, alpha);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
