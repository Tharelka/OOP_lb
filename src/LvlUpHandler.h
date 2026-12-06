#pragma once

#include <string>
#include <vector>
#include "Robot.h"
#include "ConsoleInput.h"
#include "Render.h"
#include "HealAbility.h"
#include "MeleeAttackAbility.h"
#include "RangedAttackAbility.h"
#include "TeleportAbility.h"

class LvlUpHandler {
public:
    LvlUpHandler(ConsoleInput& input, Render& render);

    void handleLvlUp(Robot& player);

private:
    ConsoleInput& input_;
    Render& render_;

    void upgradeAbilityMenu(Robot& player);
    void addNewAbilityMenu(Robot& player);
};