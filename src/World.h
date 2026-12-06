#pragma once

#include <vector>
#include "GameField.h"
#include "Position.h"
#include "Robot.h"

class World {
public:
    World(int width, int height);

    ~World();

    GameField& getField();
    const GameField& getField() const;

    bool addRobot(Robot* robot, const Position& position);

    Robot& getPlayer();
    const Robot& getPlayer() const;

    std::vector<Robot*> getRobots() const;

    int countAliveEnemies() const;

    void removeDeadRobots();

    void clear();

private:
    GameField field_;
    std::vector<Robot*> robots_;
};