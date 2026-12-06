#include "Render.h"

const std::string RESET = "\033[0m";

Render::Render(std::ostream& output, const RenderConfig& config): output_(output), config_(config) {}

void Render::draw(const World& world, const std::string& message, RenderMode mode) {
    const GameField& field = world.getField();

    output_ << '\n';
    for (int y = 0; y < field.getHeight(); ++y) {
        for (int x = 0; x < field.getWidth(); ++x) {
            char symbol = getCellSymbol(world, Position(x, y));
            std::string colorCode = "";

            if (mode == RenderMode::Enemies) {
                if (const Robot* r = field.getCell(Position(x, y)).getOccupant()) {
                    if (r->getTeam() == Team::Enemy) {
                        colorCode = getColorCode(config_.getColorForMode("EnemyColor"));
                    }
                }
            } else if (mode == RenderMode::Walls) {
                if (!field.getCell(Position(x, y)).isPassable()) {
                    colorCode = getColorCode(config_.getColorForMode("WallColor"));
                }
            } else if (mode == RenderMode::Statuses) {
                if (!field.getCell(Position(x, y)).getStatuses().empty()) {
                    colorCode = getColorCode(config_.getColorForMode("StatusColor"));
                }
            }

            if (!colorCode.empty()) {
                output_ << colorCode << symbol << RESET << ' ';
            } else {
                output_ << symbol << ' ';
            }
        }

        output_ << '\n';
    }

    printStats(world.getPlayer());
    printMessage(message);
}

void Render::clear() {
    system("cls");
}

void Render::printStats(const Robot& player) {
    output_ << "---------------------------------------------\n";
    output_ << "Здоровье: " << player.getHealth() << "/" << player.getMaxHealth() << "\n"
            << "Энергия: " << player.getEnergy() << "/" << player.getMaxEnergy() << "\n"
            << "Опыт: " << player.getExperience() << "/" << player.getExperienceToLvlUp() << "\n"
            << "Атака: " << player.getAttack() << "\n"
            << "Уровень: " << player.getLevel() << "\n";
    
    std::vector<std::string> statuses = player.getActiveStatusNames();
    if (!statuses.empty()) {
        output_ << "Статусы: ";
        for (size_t i = 0; i < statuses.size(); ++i) {
            output_ << "[" << statuses[i] << "] ";
        }
        output_ << "\n";
    } else {
        output_ << "Статусы: нет\n";
    }
}

void Render::printMessage(const std::string& message) {
    output_ << "---------------------------------------------\n";
    output_ << message << "\n";
    output_ << "---------------------------------------------\n";
}

void Render::printAbilityMenu() {
    output_ << "\n-------ВЫБОР НАЧАЛЬНОЙ СПОСОБНОСТИ---------\n";
    output_ << "1. Лечение (восстанавливает здоровье)\n";
    output_ << "2. Удар вокруг (бьет всех врагов рядом)\n";
    output_ << "3. Дальний удар (атака на расстоянии)\n";
    output_ << "4. Телепортация (перемещение по полю)\n";
    output_ << "Выберите способность (1-4): ";
}

void Render::printLvlUpHeader(int newLvl) {
    output_ << "\n=== ПОВЫШЕНИЕ УРОВНЯ! ===\n";
    output_ << "Вы достигли уровня " << newLvl << "!\n";
}

void Render::printLvlUpChoice() {
    output_ << "1. Получить новую способность\n";
    output_ << "2. Улучшить существующую\n";
    output_ << "Ваш выбор (1-2): ";
}

void Render::printUpgradeMenu(const std::vector<Ability*>& abilities) {
    output_ << "Выберите способность для улучшения:\n";
    for (size_t i = 0; i < abilities.size(); ++i) {
        output_ << i + 1 << ". " << abilities[i]->getNameAbility() << "\n";
    }
    output_ << "Ваш выбор: ";
}

void Render::printNewAbilityMenu(const std::vector<std::string>& available) {
    output_ << "Доступные новые способности:\n";
    for (size_t i = 0; i < available.size(); ++i) {
        output_ << i + 1 << ". " << available[i] << "\n";
    }
    output_ << "Ваш выбор: ";
}

void Render::printMainMenu() {
    output_ << "=== ГЛАВНОЕ МЕНЮ ===\n";
    output_ << "1. новая игра\n";
    output_ << "2. загрузить игру\n";
    output_ << "Ваш выбор: ";
}

void Render::printGameModeMenu() {
    output_ << "=== ВЫБОР РЕЖИМА ИГРЫ ===\n";
    output_ << "1. Фиксированный уровень\n";
    output_ << "2. Случайные уровни\n";
    output_ << "3. Бесконечный режим\n";
    output_ << "Ваш выбор: ";
}

void Render::printTargetMenu(const std::vector<Robot*>& targets) {
    output_ << "\nВраги в радиусе:\n";
    for (int i = 0; i < targets.size(); ++i)
        output_ << "Враг " << i + 1 << " [HP: " << targets[i]->getHealth() << "]\n";
    output_ << "Выберите номер цели (0 - отмена): ";
}

RenderMode Render::switchMode(RenderMode currentMode) const {
    if (currentMode == RenderMode::Standart) 
        return RenderMode::Enemies;

    if (currentMode == RenderMode::Enemies) 
        return RenderMode::Walls;

    if (currentMode == RenderMode::Walls) 
        return RenderMode::Statuses;

    return RenderMode::Standart;
}

char Render::getCellSymbol(const World& world, const Position& position) const {
    const Cell& cell = world.getField().getCell(position);

    if (cell.getOccupant() != nullptr)
        return getRobotSymbol(world, *cell.getOccupant());
    
    std::vector<CellStatusType> statuses = cell.getStatuses();
    if (!statuses.empty()) {
        if (statuses[0] == CellStatusType::Slow) return 'S';
        if (statuses[0] == CellStatusType::Overload) return 'O';
        if (statuses[0] == CellStatusType::Burn) return 'B';
        if (statuses[0] == CellStatusType::Shield) return 'H';
    }
    
    return getTerrainSymbol(cell.getType());
}

char Render::getTerrainSymbol(CellType type) const {
    if (type == CellType::Wall)
        return config_.getWallSymbol();
    
    return config_.getFloorSymbol();
}

char Render::getRobotSymbol(const World& world, const Robot& robot) const {
    if (&robot == &world.getPlayer())
        return config_.getPlayerSymbol();
    
    return config_.getEnemySymbol();
}

std::string Render::getColorCode(const std::string& colorName) const {
    if (colorName == "red") return "\033[31m";
    if (colorName == "green") return "\033[32m";
    if (colorName == "yellow") return "\033[33m";
    if (colorName == "blue") return "\033[34m";
    if (colorName == "magenta") return "\033[35m";
    if (colorName == "cyan") return "\033[36m";
    return "";
}