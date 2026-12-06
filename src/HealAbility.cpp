#include "HealAbility.h"
#include "ShieldStatus.h"

HealAbility::HealAbility(): healAmount_(HEAL_AMOUNT), energyCost_(HEAL_COST) {}

bool HealAbility::use(Robot& user, World& world, const Position& targetPos) {
    
    int missingHealth = user.getMaxHealth() - user.getHealth();
    int overheal = 0;

    if (healAmount_ > missingHealth)
        overheal = healAmount_ - missingHealth;
    
    user.heal(healAmount_);

    if (overheal > 0)
        user.addStatus(new ShieldStatus(overheal));

    return true;
}

std::string HealAbility::getNameAbility() const {
    return "Лечение";
}

int HealAbility::getEnergyCost() const {
    return energyCost_;
}

void HealAbility::upgradeAbility() {
    healAmount_ += HEAL_UPGRADE_AMOUNT;
}