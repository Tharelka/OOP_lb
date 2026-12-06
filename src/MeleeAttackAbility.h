#pragma once

#include "Ability.h"
#include "World.h"
#include "Robot.h"

class MeleeAttackAbility: public Ability {
public:
    MeleeAttackAbility();

    bool use(Robot& user, World& world, const Position& targetPos) override;

    std::string getNameAbility() const override; 
    int getEnergyCost() const override;

    void upgradeAbility() override;

private:
    int damage_;
    int radius_;
    int energyCost_;
};