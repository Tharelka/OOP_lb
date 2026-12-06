#include "GameField.h"
#include <stdexcept>
#include <string>

GameField::GameField(int width, int height): width_(width), height_(height) {
    if (width_ < minSize || width_ > maxSize || height_ < minSize || height_ > maxSize) {
        throw std::out_of_range("Размер поля должен быть от " 
            + std::to_string(minSize) + " до " + std::to_string(maxSize));
    }

    int count = width_ * height_;
    for (int i = 0; i < count; ++i) {
        cells_.push_back(Cell(CellType::Floor));
    }
}

int GameField::getWidth() const{
    return width_;
}

int GameField::getHeight() const {
    return height_;
}

bool GameField::isInside(const Position& position) const {
    return position.getX() >= 0 && position.getX() < width_ &&
        position.getY() >=0 && position.getY() < height_;
}

Cell& GameField::getCell(const Position& position) {
    if (!isInside(position)) throw std::out_of_range("Клетка вне поля");

    int index = position.getY() * width_ + position.getX();
    return cells_[index];
}

const Cell& GameField::getCell(const Position& position) const {
    if (!isInside(position)) throw std::out_of_range("Клетка вне поля");

    int index = position.getY() * width_ + position.getX();
    return cells_[index];
}

bool GameField::placeRobot(Robot& robot, const Position& position) {
    Cell& cell = getCell(position);
    
    if (containsRobot(robot) || !cell.placeOccupant(robot))
        return false;
    
    return true;
}

bool GameField::moveRobot(Robot& robot, const Position& movePos) {
    if (!containsRobot(robot) || !isInside(movePos)) return false;

    Cell* origin = findCellRobot(robot);
    Cell& movCell = getCell(movePos);
    
    if (origin == nullptr || !movCell.placeOccupant(robot)) return false;

    std::vector<CellStatusType> cellStatuses = movCell.getStatuses();
    for (CellStatusType type: cellStatuses) {
        if (type != CellStatusType::None)
            robot.applyCellStatus(type);
    }

    if (!cellStatuses.empty())
        movCell.removeRandomStatus();

    origin->clearCellOccupant();
    return true;
}

bool GameField::containsRobot(const Robot& robot) const {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (cells_[y * width_ + x].getOccupant() == &robot)
                return true;
        }
    }

    return false;
}

void GameField::removeRobot(Robot& robot) {
    Cell* cell = findCellRobot(robot);
    if (cell != nullptr)
        cell->clearCellOccupant();
}

Position GameField::getPosRobot(const Robot& robot) const{
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (cells_[y * width_ + x].getOccupant() == &robot)
                return Position(x, y);
        }
    }

    throw std::out_of_range("Робота нет на поле");
}

Cell* GameField::findCellRobot(const Robot& robot) {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            Cell& cell = cells_[y * width_ + x];
            if (cell.getOccupant() == &robot)
                return &cell;
        }
    }

    return nullptr;
}