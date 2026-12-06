#include "ConsoleInput.h"

ConsoleInput::ConsoleInput(std::istream& in, std::ostream& out): in_(in), out_(out) {}

char ConsoleInput::readLetter() {
    std::string line;
    if (!std::getline(in_, line)) {
        return 'q';
    }

    for (char symbol : line) {
        if (!std::isspace(symbol)) {
            return std::tolower(symbol);
        }
    }

    return 0;
}

bool ConsoleInput::readCoordinates(int& outX, int& outY) {
    out_ << "\nВведите координаты (X, Y) для телепортации (0, 0) - отмена\n";
    in_ >> outX >> outY;
    if (outX == 0 && outY == 0) {
            return false;
    }

    return true;
}

int ConsoleInput::readNumber() {
    int choice;
    in_ >> choice;
    return choice;
}