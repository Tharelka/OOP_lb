#include "OverloadStatus.h"

OverloadStatus::OverloadStatus(): isActive_(true) {}

void OverloadStatus::update(StepPhase phase, Robot& owner) {
    if (phase == StepPhase::abilityAttempt)
        isActive_ = false;
} 

int OverloadStatus::modifyDamage(int dmg) {
    return dmg;
}

bool OverloadStatus::canMove() const {
    return true;
}

bool OverloadStatus::canUseAbility() {
    return false;
}

bool OverloadStatus::isExpired() const {
    return !isActive_;
}

std::string OverloadStatus::getName() const {
    return "Перегрузка";
}

void OverloadStatus::merge(Status* merge) {}