#include "RangedAttackAbility.h"
#include "BurnStatus.h"
#include "GameConfig.h"

RangedAttackAbility::RangedAttackAbility(): damage_(RANGED_DAMAGE), radius_(RANGED_RADIUS), energyCost_(RANGED_COST) {}

bool RangedAttackAbility::use(Robot& user, World& world, const Position& targetPos) {
    
    Position userPos = world.getField().getPosRobot(user);
    if (userPos.getDistanceTo(targetPos) > radius_)
        return false;

    Robot* target = world.getField().getCell(targetPos).getOccupant();

    if (target == nullptr || !target->isAlive() ||  !user.isEnemy(*target))
        return false;

    target->haveDamage(damage_);
    target->addStatus(new BurnStatus(BURN_DURATION, BURN_DAMAGE));
    
    if (!target->isAlive())
        user.addExperience(10);

    return true;
}

std::string RangedAttackAbility::getNameAbility() const {
    return "Дальний удар";
}

int RangedAttackAbility::getEnergyCost() const {
    return energyCost_;
}

void RangedAttackAbility::upgradeAbility() {
    damage_ += RANGED_UPGRADE_DAMAGE;
}