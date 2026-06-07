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
        {{layout::CX, 140}, 12, palette::InstOpenAI, "OPENAI", NodeImportance::Major},
        {{layout::CX - 46.0f, 204}, 9, palette::InstDeepMind, "DEEPMIND", NodeImportance::Standard},
        {{layout::CX + 46.0f, 204}, 9, palette::InstAnthropic, "ANTHROPIC", NodeImportance::Standard},
        {{layout::CX - 58.0f, 276}, 9, palette::InstMeta, "META", NodeImportance::Standard},
        {{layout::CX, 300}, 9, palette::InstMicrosoft, "MSFT", NodeImportance::Standard},
        {{layout::CX + 58.0f, 276}, 9, palette::InstNvidia, "NVIDIA", NodeImportance::Standard},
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
    icon::drawMapContour(sceneTime, alpha * 0.4f);
    
    // Command Map Aesthetics
    DrawRectangleLines(10, 10, px::VW - 20, px::VH - 20, palette::WithAlpha(palette::ResearchBlue, 0.15f * alpha));
    for (int i = 0; i < 4; i++) {
        const int cornerX = (i % 2) ? px::VW - 30 : 10;
        const int cornerY = (i / 2) ? px::VH - 30 : 10;
        DrawRectangle(cornerX, cornerY, 20, 2, palette::WithAlpha(palette::ResearchBlue, 0.4f * alpha));
        DrawRectangle(cornerX, cornerY, 2, 20, palette::WithAlpha(palette::ResearchBlue, 0.4f * alpha));
    }

    civ::drawCenterReticle(sceneTime, palette::ResearchBlue, alpha);
    civ::drawSignalRain(20, layout::CENTER_Y + 8, 230, layout::CENTER_H - 18, 28,
                        palette::ResearchBlue, sceneTime, alpha * 0.5f);

    // Institutional Nervous System Connections
    DrawLine(layout::CX, 154, layout::CX, 330,
             palette::WithAlpha(palette::ResearchBlueDim, alpha * 0.35f));

    const float networkT = motion::smoothstep(0.5f, 3.5f, sceneTime);
    for (auto& e : network_) { 
        e.setAlpha(alpha * networkT * 0.72f); 
        e.draw(sceneTime); 
    }

    for (size_t i = 0; i < institutions_.size(); ++i) {
        const float appear = motion::delayedLerp(0.0f, 1.0f, sceneTime, 0.3f + i * 0.2f, 0.5f);
        institutions_[i].setDrawProgress(appear);
        institutions_[i].setAlpha(alpha * appear);
        institutions_[i].draw(sceneTime);
        
        // Command map labels
        if (appear > 0.8f) {
            char meta[32];
            std::snprintf(meta, sizeof(meta), "SECTOR_%02d", (int)i);
            DrawText(meta, institutions_[i].position().x + 12, institutions_[i].position().y - 4, 4, palette::WithAlpha(palette::ArchiveMuted, 0.6f * alpha));
        }
    }

    if (beats_.passed("edges_pulse", sceneTime)) {
        icon::drawMachineLabel(30, 118, "CIVILIZATION_ACTORS", palette::ResearchBlue,
                               alpha * motion::smoothstep(2.5f, 3.4f, sceneTime));
        icon::drawMachineLabel(168, 328, "HISTORY_MAP", palette::ComputeGreen,
                               alpha * motion::smoothstep(3.2f, 4.2f, sceneTime));
    }

    if (beats_.passed("end_card", sceneTime)) {
        const float finale = motion::smoothstep(7.0f, 8.5f, sceneTime) * alpha;
        DrawRectangle(22, 306, 226, 42, palette::WithAlpha(palette::ArchiveGraphite, 0.92f * finale));
        DrawRectangleLines(22, 306, 226, 42, palette::WithAlpha(palette::ResearchBlue, finale));
        DrawText("THE MODERN AI RACE", 38, 315, 6, palette::WithAlpha(palette::ArchiveText, finale));
        DrawText("HAD BEGUN.", 38, 328, 6, palette::WithAlpha(palette::ArchiveText, finale));
        DrawText("FOUNDERCORE // CIVILIZATION OS", 38, 341, 4,
                 palette::WithAlpha(palette::ArchiveMuted, finale));
    }

    civ::drawEditorialFrame({"2026", "THE AI RACE BEGINS.", "WE LIVE INSIDE THE MAP.",
                             "STRATEGIC CLARITY", "INSTITUTIONS / FLOWS / CONSEQUENCES",
                             "LIVING HISTORICAL MACHINE", palette::ResearchBlue, 9, 4},
                            story, sceneTime, alpha);
    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
