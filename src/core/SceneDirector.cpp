#include "core/SceneDirector.hpp"
#include "core/Motion.hpp"

void SceneDirector::addScene(std::unique_ptr<Scene> scene) {
    scenes_.push_back(std::move(scene));
}

void SceneDirector::start() {
    if (scenes_.empty()) return;
    currentIndex_ = 0;
    sceneTime_ = 0.0f;
    totalTime_ = 0.0f;
    finished_ = false;
    started_ = true;
    transitioning_ = false;
    camera_.snapTo(1.0f, {0, 0});
    story_.resetForScene(0);
    guard_.reset();
    scenes_[0]->onEnter(story_, guard_);
}

float SceneDirector::transitionDuration(int fromScene) const {
    switch (transition::kindForExit(fromScene)) {
        case TransitionKind::RewindSmash: return 0.55f;
        case TransitionKind::TimelineWhip: return 0.45f;
        case TransitionKind::DataWipe: return 0.4f;
        case TransitionKind::AlertInterrupt: return 0.35f;
        default: return 0.4f;
    }
}

void SceneDirector::beginTransition(int toIndex) {
    if (toIndex < 0 || toIndex >= static_cast<int>(scenes_.size())) {
        if (attractLoop_) beginTransition(0);
        else finished_ = true;
        return;
    }
    transitioning_ = true;
    transitionFrom_ = currentIndex_;
    transitionTo_ = toIndex;
    transitionT_ = 0.0f;
    transitionKind_ = transition::kindForExit(transitionFrom_);
    transitionDur_ = transitionDuration(transitionFrom_);
}

void SceneDirector::update(float dt) {
    if (!started_ || finished_) return;
    const float scaledDt = paused_ ? 0.0f : tempo_.scaleDt(dt);
    totalTime_ += tempo_.scaleDt(dt);
    camera_.update(scaledDt);

    if (transitioning_) {
        transitionT_ += scaledDt / transitionDur_;
        if (transitionT_ >= 1.0f) {
            transitioning_ = false;
            scenes_[transitionFrom_]->onExit();
            currentIndex_ = transitionTo_;
            sceneTime_ = 0.0f;
            camera_.snapTo(1.0f, {0, 0});
            story_.resetForScene(currentIndex_);
            guard_.reset();
            scenes_[currentIndex_]->onEnter(story_, guard_);
        }
        return;
    }

    sceneTime_ += scaledDt;
    scenes_[currentIndex_]->update(scaledDt, sceneTime_, camera_, story_, guard_);

    const float lead = transitionDur_;
    if (sceneTime_ >= scenes_[currentIndex_]->duration() - lead) {
        beginTransition(currentIndex_ + 1);
    }
}

void SceneDirector::draw() {
    if (!started_ || scenes_.empty()) return;

    if (transitioning_) {
        const float t = motion::easeInOutCubic(transitionT_);
        scenes_[transitionFrom_]->draw(scenes_[transitionFrom_]->duration(), 1.0f - t, camera_, story_);
        scenes_[transitionTo_]->draw(0.0f, t, camera_, story_);
        transition::drawOverlay(transitionKind_, t, 1.0f);
    } else {
        scenes_[currentIndex_]->draw(sceneTime_, 1.0f, camera_, story_);
    }
}

void SceneDirector::goToScene(int index) {
    if (index < 0 || index >= static_cast<int>(scenes_.size())) return;
    if (index == currentIndex_ && !transitioning_) return;
    if (transitioning_) return;
    beginTransition(index);
}

void SceneDirector::restart() {
    if (currentIndex_ >= 0 && currentIndex_ < static_cast<int>(scenes_.size())) {
        scenes_[currentIndex_]->onExit();
    }
    start();
}
