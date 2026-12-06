#include "BurnStatus.h"

BurnStatus::BurnStatus(int duration, int dmgPerStep): stepDuration_(duration), dmgPerStep_(dmgPerStep) {}

void BurnStatus::update(StepPhase phase, Robot& owner) {
    if (phase == StepPhase::start)
        owner.haveDamage(dmgPerStep_, true);
    else if (phase == StepPhase::end)
        stepDuration_--;
}

int BurnStatus::modifyDamage(int dmg) {
    return dmg;
}

bool BurnStatus::canMove() const {
    return true;
}

bool BurnStatus::canUseAbility() {
    return true;
}

bool BurnStatus::isExpired() const {
    return stepDuration_ <= 0;
}

std::string BurnStatus::getName() const {
    return "Горение";
}

void BurnStatus::merge(Status* other) {
    if (other->getName() == "Горение")
        stepDuration_++;
}