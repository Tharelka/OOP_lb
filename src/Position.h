#pragma once

enum class direction {
    Left,
    Right,
    Up,
    Down
};

class Position {
public:
    Position();

    Position(int x, int y);

    int getX() const;
    int getY() const;
    int getDistanceTo(const Position& other) const;

    Position moved(direction direction) const;

private:
    int x_;
    int y_;
};