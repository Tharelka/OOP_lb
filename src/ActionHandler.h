#pragma once
#include <string>
#include "Robot.h"
#include "Render.h"
#include "World.h"
#include "MoveController.h"
#include "Position.h"
#include "ConsoleInput.h"

class ActionHandler {
public:
    ActionHandler(World& world, MoveController& moveController, ConsoleInput& input, Render& render);

    std::string handleMove(Robot& player, direction dir);

    std::string handleAbility(Robot& player, const std::string& abilityName);

    std::string handleRangedAttack(Robot& player);

    std::string handleTeleport(Robot& player);

private:
    World& world_;
    MoveController& moveController_;
    ConsoleInput& input_;
    Render& render_;
};