#pragma once

#include <vector>
#include "Cell.h"
#include "Robot.h"
#include "Position.h"


class Robot;

class GameField {
public:
    static const int minSize = 5;
    static const int maxSize = 30;

    GameField(int width, int height);

    int getWidth() const;
    int getHeight() const;

    bool isInside(const Position& position) const;
    Cell& getCell(const Position& position);
    const Cell& getCell(const Position& position) const;

    bool placeRobot(Robot& robot, const Position& position);
    bool moveRobot(Robot& robot, const Position& movePos);
    bool containsRobot(const Robot& robot) const;
    void removeRobot(Robot& robot);
    Position getPosRobot(const Robot& robot) const;

private:
    Cell* findCellRobot(const Robot& robot);

    int width_;
    int height_;
    std::vector<Cell> cells_;
};