#include "TeleportAbility.h"

TeleportAbility::TeleportAbility(): radius_(TELEPORT_RADIUS), energyCost_(TELEPORT_COST) {}

bool TeleportAbility::use(Robot& user, World& world, const Position& targetPos) {
    Position userPos = world.getField().getPosRobot(user);

    if (!world.getField().isInside(targetPos)) 
        return false;

    if (userPos.getDistanceTo(targetPos) > radius_)
        return false;
    
    if (!world.getField().getCell(targetPos).isFree())
        return false;
    
    world.getField().moveRobot(user, targetPos);
    return true;
}

std::string TeleportAbility::getNameAbility() const {
    return "Телепортация";
}

int TeleportAbility::getEnergyCost() const {
    return energyCost_;
}

void TeleportAbility::upgradeAbility() {
    upgradeLimit_++;
    if (upgradeLimit_ <= 2) 
        energyCost_ -= TELEPORT_UPGRADE;
}