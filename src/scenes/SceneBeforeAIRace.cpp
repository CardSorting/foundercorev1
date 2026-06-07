#include "scenes/SceneBeforeAIRace.hpp"
#include "systems/PrimitiveIcon.hpp"
#include "systems/Placard.hpp"
#include "render/Palette.hpp"
#include "core/Layout.hpp"
#include "core/Motion.hpp"

SceneBeforeAIRace::SceneBeforeAIRace() : timeline_(layout::makeTimeline()) {}

void SceneBeforeAIRace::onEnter(StoryState& story, CompositionGuard& guard) {
    Scene::onEnter(story, guard);
    beats_.clear();
    beats_.beat("title", 0.0f);
    beats_.beat("tower_1", 0.5f);
    beats_.beat("tower_all", 1.5f);
    beats_.beat("lab_pulse", 3.0f);
    beats_.reset();

    towers_ = {
        {{layout::CX, 338}, 46, 148, palette::InstGoogle, palette::InstGoogle, "GOOGLE"},
        {{78, 370}, 34, 118, palette::InstMeta, palette::InstMeta, "META"},
        {{192, 374}, 34, 122, palette::InstMicrosoft, palette::InstMicrosoft, "MSFT"},
        {{layout::CX, 430}, 40, 86, palette::InstAmazon, palette::InstAmazon, "AMZN"},
    };
    timeline_.setActiveYear(2015);
}

void SceneBeforeAIRace::update(float dt, float sceneTime, CameraRig& /*camera*/,
                               StoryState& story, CompositionGuard& /*guard*/) {
    story.lerpToward(dt, 0.1f, 0.05f, 0.1f, 0.15f);
    beats_.update(sceneTime, nullptr);
    timeline_.update(dt, sceneTime);
}

void SceneBeforeAIRace::draw(float sceneTime, float alpha, CameraRig& /*camera*/,
                             const StoryState& /*story*/) {
    icon::drawGridBackground(sceneTime, alpha);
    icon::drawHorizonLine(layout::HORIZON_Y + 20, palette::ArchiveMuted, 0.5f * alpha);

    DrawText("REWIND TO 2015", layout::CX - 50, layout::HEADER_Y, 8,
             palette::WithAlpha(palette::ArchiveText, alpha));
    DrawText("AI BEHIND WALLS", layout::CX - 48, layout::HEADER_Y + 14, 8,
             palette::WithAlpha(palette::ResearchBlueDim, alpha));

    const float rewind = motion::smoothstep(0.0f, 1.3f, sceneTime);
    DrawLine(layout::CX, 78, layout::CX, 168,
             palette::WithAlpha(palette::ArchiveMuted, alpha * (1.0f - rewind * 0.35f)));
    DrawText("2022", layout::CX - 12, 78, 5, palette::WithAlpha(palette::AlertRed, alpha * (1.0f - rewind)));
    DrawText("2015", layout::CX - 12, 150, 6, palette::WithAlpha(palette::ArchiveText, alpha));
    DrawCircle(layout::CX, px::snap(78.0f + rewind * 72.0f), 4,
               palette::WithAlpha(palette::ResearchBlue, alpha));

    for (size_t i = 0; i < towers_.size(); ++i) {
        const float t = motion::delayedLerp(0.0f, 1.0f, sceneTime, 0.4f + i * 0.25f, 0.5f);
        const float lab = beats_.passed("lab_pulse", sceneTime) ? motion::pulse(sceneTime, 0.5f) * 0.6f : 0.2f;
        icon::drawInstitutionTower(towers_[i].base, towers_[i].width, towers_[i].height,
                                   towers_[i].body, towers_[i].accent, sceneTime, lab, alpha * t);
        if (t > 0.5f) {
            placard::drawNameplate({towers_[i].base.x, towers_[i].base.y - towers_[i].height - 4},
                                   towers_[i].name, towers_[i].accent, alpha * t * 0.8f);
        }
    }

    timeline_.setAlpha(alpha);
    timeline_.draw(sceneTime);
}
