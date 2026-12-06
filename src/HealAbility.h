#pragma once

#include "Ability.h"
#include "Robot.h"

class HealAbility: public Ability {
public:
    HealAbility();

    bool use(Robot& user, World& world, const Position& targetPos) override;

    std::string getNameAbility() const override; 
    int getEnergyCost() const override;

    void upgradeAbility() override;

private:
    int healAmount_;
    int energyCost_;
};