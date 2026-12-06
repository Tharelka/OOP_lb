#pragma once

#include "World.h"
#include "MoveController.h"

class EnemyController {
public:
    EnemyController(World& world, MoveController& moveController);

    void makeStep();

private:
    void moveEnemy(Robot& enemy);

    World& world_;
    MoveController& moveController_;
};