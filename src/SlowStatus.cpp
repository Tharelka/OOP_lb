#include "SlowStatus.h"

SlowStatus::SlowStatus(): stepDuration_(SLOW_DURATION) {}

void SlowStatus::update(StepPhase phase, Robot& owner) {
    if (phase == StepPhase::end)
        stepDuration_--;
}

int SlowStatus::modifyDamage(int dmg) {
    return dmg;
}

bool SlowStatus::canMove() const {
    return false;
}

bool SlowStatus::canUseAbility() {
    return true;
}

bool SlowStatus::isExpired() const {
    return stepDuration_ <= 0;
}

std::string SlowStatus::getName() const {
    return "Замедление";
}

void SlowStatus::merge(Status* other) {
    if (other->getName() == "Замедление")
        stepDuration_++;
}