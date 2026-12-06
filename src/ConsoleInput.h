#pragma once

#include <string>
#include <istream>
#include <ostream>
#include <ctype.h>

class ConsoleInput {
public:
    ConsoleInput(std::istream& in, std::ostream& out);

    char readLetter();
    bool readCoordinates(int& outX, int& outY);
    int readNumber();

private:
    std::istream& in_;
    std::ostream& out_;
};