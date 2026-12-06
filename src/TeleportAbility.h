#pragma once

#include "Ability.h"
#include "GameField.h"
#include "World.h"
#include "Robot.h"

class TeleportAbility: public Ability {
public:
    TeleportAbility();

    bool use(Robot& user, World& world, const Position& targetPos) override;

    std::string getNameAbility() const override; 
    int getEnergyCost() const override;

    void upgradeAbility() override;

private:
    int radius_;
    int energyCost_;
    int upgradeLimit_ = 0;
};