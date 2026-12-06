#include "Position.h"

Position::Position(): x_(0), y_(0) {}

Position::Position(int x, int y): x_(x), y_(y) {}

int Position::getX() const {
    return x_;
}

int Position::getY() const {
    return y_;
}

Position Position::moved(direction direction) const {
    if (direction == direction::Left) {
        return Position(x_ - 1, y_);
    }
    if (direction == direction::Right) {
        return Position(x_ + 1, y_);
    }
    if (direction == direction::Up) {
        return Position(x_, y_ - 1);
    }
    if (direction == direction::Down) {
        return Position(x_, y_ + 1);
    }

    return Position(x_, y_);
}

int Position::getDistanceTo(const Position& other) const {
    int dx = x_ - other.x_;
    int dy = y_ - other.y_;
    
    if (dx < 0) {
        dx = -dx;
    }

    if (dy < 0) {
        dy = -dy;
    }
    
    return dx + dy;
}