#pragma once

#include "GameField.h"
#include "Position.h"
#include "Robot.h"
#include "Cell.h"

class GameField;

class MoveController {
public:
    explicit MoveController(GameField& field);

    Action tryStep(Robot& robot, const Position& destination);

private:
    GameField& field_;
};