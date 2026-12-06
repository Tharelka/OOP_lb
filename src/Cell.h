#pragma once

#include <vector>

class Robot;

enum class CellType {
    Wall,
    Floor
};

enum class CellStatusType {
    None,
    Slow,
    Overload,
    Burn,
    Shield
};

class Cell {
public:
    Cell();
    Cell(CellType type);

    CellType getType() const;
    bool setType(CellType type);

    bool isPassable() const;
    bool isFree() const;

    Robot* getOccupant() const;

    bool placeOccupant(Robot& robot);
    void clearCellOccupant();

    void addStatus(CellStatusType type);
    std::vector<CellStatusType> getStatuses() const;
    void removeRandomStatus();

private:
    CellType type_;
    Robot* occupant_;
    std::vector<CellStatusType> statuses_;
};