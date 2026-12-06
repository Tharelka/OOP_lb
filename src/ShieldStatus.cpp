#include "ShieldStatus.h"

ShieldStatus::ShieldStatus(int shieldAmount): shieldAmount_(shieldAmount) {}

void ShieldStatus::update(StepPhase phase, Robot& owner) {
    if (phase == StepPhase::end) {
        if (shieldAmount_ > 0)
            shieldAmount_--;
    }
}

int ShieldStatus::modifyDamage(int dmg) {
    if (isExpired())
        return dmg;


    if (dmg <= shieldAmount_) {
        shieldAmount_ -= dmg;
        return 0;
    } else {
        int res = dmg - shieldAmount_;
        shieldAmount_ = 0;
        return res;
    }
}

bool ShieldStatus::canMove() const {
    return true;
}

bool ShieldStatus::canUseAbility() {
    return true;
}

bool ShieldStatus::isExpired() const {
    return shieldAmount_ <= 0;
}

std::string ShieldStatus::getName() const {
    return "Щит";
}

void ShieldStatus::merge(Status* other) {
    if (other->getName() == "Щит")
        shieldAmount_ += SHIELD_AMOUNT;
}