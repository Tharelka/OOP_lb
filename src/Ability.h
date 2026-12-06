#pragma once

#include <string>
#include "Position.h"

class Robot;
class World;

class Ability {
public:
    virtual ~Ability() = default;

    virtual bool use(Robot& user, World& world, const Position& targetPos) = 0;

    virtual std::string getNameAbility() const = 0;

    virtual int getEnergyCost() const = 0;

    virtual void upgradeAbility() = 0;
};