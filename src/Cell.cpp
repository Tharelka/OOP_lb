#include "Cell.h"
#include "Robot.h"

Cell::Cell(): type_(CellType::Floor), occupant_(nullptr) {}

Cell::Cell(CellType type): type_(type), occupant_(nullptr) {}

CellType Cell::getType() const {
    return type_;
}

bool Cell::setType(CellType type) {
    if (occupant_ != nullptr && type == CellType::Wall)
        return false;
    
    type_ = type;
    return true;
}

bool Cell::isPassable() const {
    return type_ == CellType::Floor;
}

bool Cell::isFree() const {
    return occupant_ == nullptr && isPassable();
}

Robot* Cell::getOccupant() const {
    return occupant_;
}

bool Cell::placeOccupant(Robot& robot) {
    if (!isFree()) return false;

    occupant_ = &robot;
    return true;
}

void Cell::clearCellOccupant() {
    occupant_ = nullptr;
}

void Cell::addStatus(CellStatusType type) {
    if (statuses_.size() < 2)
        statuses_.push_back(type);
}

std::vector<CellStatusType> Cell::getStatuses() const {
    return statuses_;
}

void Cell::removeRandomStatus() {
    if (!statuses_.empty()) {
        int index = rand() % statuses_.size();
        statuses_.erase(statuses_.begin() + index);
    }
}