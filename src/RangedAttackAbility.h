#pragma once

#include "Ability.h"
#include "GameField.h"
#include "World.h"
#include "Robot.h"

class RangedAttackAbility: public Ability {
public:
    RangedAttackAbility();

    bool use(Robot& user, World& world, const Position& targetPos) override;

    std::string getNameAbility() const override; 
    int getEnergyCost() const override;

    void upgradeAbility() override;

private:
    int damage_;
    int radius_;
    int energyCost_;
};