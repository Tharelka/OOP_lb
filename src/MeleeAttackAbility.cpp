#include "MeleeAttackAbility.h"
#include "OverloadStatus.h"

MeleeAttackAbility::MeleeAttackAbility(): damage_(MELEE_DAMAGE), radius_(MELEE_RADIUS), energyCost_(MELEE_COST) {}

bool MeleeAttackAbility::use(Robot& user, World& world, const Position& targetPos) {

    Position userPos = world.getField().getPosRobot(user);

    std::vector<Robot*> allRobots = world.getRobots();
    for (Robot* target: allRobots) {

        if (target == nullptr || !target->isAlive() || target == &user)
            continue;
        
        if (!user.isEnemy(*target))
            continue;

        Position targerPosObj = world.getField().getPosRobot(*target);
        if (userPos.getDistanceTo(targerPosObj) <= radius_) {
            target->haveDamage(damage_);
            target->addStatus(new OverloadStatus());
        }
    }

    return true;
}

std::string MeleeAttackAbility::getNameAbility() const {
    return "Удар вокруг";
}

int MeleeAttackAbility::getEnergyCost() const {
    return energyCost_;
}

void MeleeAttackAbility::upgradeAbility() {
    radius_ += 1;
}
