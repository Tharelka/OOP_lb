#pragma once

#include <ostream>
#include <string>
#include "Position.h"
#include "World.h"
#include "Ability.h"
#include "RenderConfig.h"

enum class RenderMode {
    Standart,
    Enemies,
    Walls,
    Statuses
};

class Render {
public:

    explicit Render(std::ostream& output, const RenderConfig& config);
    
    void draw(const World& world, const std::string& message, RenderMode mode);
    void clear();

    void printStats(const Robot& player);
    void printMessage(const std::string& message);

    void printAbilityMenu();
    void printLvlUpHeader(int newLvl);
    void printLvlUpChoice();
    void printUpgradeMenu(const std::vector<Ability*>& abilities);
    void printNewAbilityMenu(const std::vector<std::string>& available);

    void printMainMenu();
    void printGameModeMenu();
    void printTargetMenu(const std::vector<Robot*>& targets);

    RenderMode switchMode(RenderMode currentMode) const;

private:
    char getCellSymbol(const World& world, const Position& position) const;

    char getTerrainSymbol(CellType type) const;

    char getRobotSymbol(const World& world, const Robot& robot) const;

    std::string getColorCode(const std::string& colorName) const;

    std::ostream& output_;
    const RenderConfig& config_;
};