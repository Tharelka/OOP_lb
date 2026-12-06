#include <iostream>
#include <exception>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include "Game.h"
#include "FixedLevelStrategy.h"
#include "RandomLevelStrategy.h"
#include "InfiniteLevelStrategy.h"
#include "LevelBuilder.h"
#include "World.h"

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    srand(time(nullptr));

    try {
        
        ConsoleInput input(std::cin, std::cout);
        std::cout << "=== ВЫБОР РЕЖИМА ИГРЫ ===\n";
        std::cout << "1. Фиксированные уровни\n2. Случайные уровни\n3. Бесконечный режим\n";
        std::cout << "Ваш выбор: ";
        int mode = input.readNumber();

        if (mode == 1) {
            Game<FixedLevelStrategy> game(std::cin, std::cout);
            game.run();
        } else if (mode == 2) {
            Game<RandomLevelStrategy> game(std::cin, std::cout);
            game.run();
        } else if (mode == 3) {
            Game<InfiniteLevelStrategy> game(std::cin, std::cout);
            game.run();
        } else {
            std::cout << "Неверный выбор\n";
            return 1;
        }
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }

    return 0;
}