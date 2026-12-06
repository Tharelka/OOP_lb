#include "World.h"
#include <stdexcept>

World::World(int width, int height): field_(width, height) {}

World::~World() {
    for (Robot* robot: robots_) {
        delete robot;
    }
}

GameField& World::getField() {
    return field_;
}

const GameField& World::getField() const {
    return field_;
}

bool World::addRobot(Robot* robot, const Position& position) {
    if (robot == nullptr)
        return false;
    
    if (!field_.placeRobot(*robot, position))
        return false;
    
    robots_.push_back(robot);
    return true;
}

Robot& World::getPlayer() {
    for (Robot* robot: robots_) {
        if (robot->getTeam() == Team::Player)
            return *robot;
    }

    throw std::logic_error("В мире нет робота игрока");
}

const Robot& World::getPlayer() const {
    for (Robot* robot: robots_) {
        if (robot->getTeam() == Team::Player)
            return *robot;
    }

    throw std::logic_error("В мире нет робота игрока");
}

std::vector<Robot*> World::getRobots() const{
    return robots_;
}

int World::countAliveEnemies() const {
    int count = 0;
    for (Robot* robot: robots_) {
        if (robot->isAlive() && robot->getTeam() == Team::Enemy)
            ++count;
    }
    
    return count;
}

void World::removeDeadRobots() {
    for (Robot* robot: robots_) {
        if (!robot->isAlive())
            field_.removeRobot(*robot);
    }
}

void World::clear() {
    for (Robot* robot: robots_) {
        delete robot;
    }

    robots_.clear();

    for (int y = 0; y < field_.getHeight(); ++y) {
        for (int x = 0; x < field_.getWidth(); ++x) {
            field_.getCell(Position(x, y)).setType(CellType::Floor);
            field_.getCell(Position(x, y)).clearCellOccupant();
        }
    }
}