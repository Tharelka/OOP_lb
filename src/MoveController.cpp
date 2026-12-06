#include "MoveController.h"

MoveController::MoveController(GameField& field): field_(field) {}

Action MoveController::tryStep(Robot& robot, const Position& destination) {
    if (!robot.isAlive())
        return Action::noAction;

    if (!field_.containsRobot(robot))
        return Action::noAction;

    if (!field_.isInside(destination))
        return Action::noAction;
    
    Position origin = field_.getPosRobot(robot);

    if (origin.getDistanceTo(destination) != 1)
        return Action::noAction;
    
    Cell& destCell = field_.getCell(destination);
    
    if (!destCell.isPassable())
        return Action::noAction;
    
    Robot* occupant = destCell.getOccupant();
    if (occupant != nullptr)
        return robot.interaction(*occupant);
    
    field_.moveRobot(robot, destination);
    return Action::Move;    
}