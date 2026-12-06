#include "LevelBuilder.h"
#include <stdexcept>
#include <fstream>

void LevelBuilder::buildLevel(World& world, const PlayerStats* stats, bool random, int curLevel) {
    buildWalls(world, random);
    generateCellStatuses(world);
    createPlayer(world, stats);
    createEnemies(world, random, curLevel);
}

void LevelBuilder::buildWalls(World& world, bool random) {
    GameField& field = world.getField();
    int width = field.getWidth();
    int height = field.getHeight();

    for (int x = 0; x < width; ++x) {
        field.getCell(Position(x, 0)).setType(CellType::Wall);
        field.getCell(Position(x, height - 1)).setType(CellType::Wall);
    }

    for (int y = 0; y < height; ++y) {
        field.getCell(Position(0, y)).setType(CellType::Wall);
        field.getCell(Position(width - 1, y)).setType(CellType::Wall);
    }

    if (random) {
        for (int y = 1; y < height - 1; ++y) {
            for (int x = 1; x < width - 1; ++x) {
                if (rand() % 100 < 15)
                    field.getCell(Position(x, y)).setType(CellType::Wall);
            }
        }
    } else {
        for (int y = 3; y <= 6; ++y) {
            field.getCell(Position(5, y)).setType(CellType::Wall);
        }

        for (int x = 8; x <= 14; ++x) {
            field.getCell(Position(x, 4)).setType(CellType::Wall);
        }
    }
}

void LevelBuilder::buildFromFile(World& world, const std::string& filename, const PlayerStats* stats) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::invalid_argument("Не удалось открыть файл карты: " + filename);
    }

    std::vector<std::string> layout;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) layout.push_back(line);
    }
    file.close();

    if (layout.empty()) {
        throw std::invalid_argument("Файл карты пуст");
    }

    int width = layout[0].size();
    int height = layout.size();
    world = World(width, height);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            char symbol = layout[y][x];
            Position pos(x, y);

            if (symbol == '#') {
                world.getField().getCell(pos).setType(CellType::Wall);
            } else if (symbol == 'P') {
                Robot* player;

                if (stats == nullptr) {
                    player = createRobot(Team::Player, PLAYER_START_HP, PLAYER_START_HP, PLAYER_START_ATTACK, PLAYER_START_LVL, PLAYER_START_EXP, START_EXP_TO_LVL_UP, {});
                } else {
                    player = createRobot(Team::Player, stats->health, stats->maxHealth, stats->attack, stats->lvl, stats->exp, stats->expToLvlUp, stats->abilities);
                }

                world.addRobot(player, pos);
            } else if (symbol == 'E') {
                Robot* enemy = createRobot(Team::Enemy, ENEMY_START_HP, ENEMY_START_HP, ENEMY_START_ATTACK, ENEMY_START_LVL, ENEMY_START_EXP, ENEMY_EXP_TO_LVL_UP, {});
                world.addRobot(enemy, pos);
            }
        }
    }
}

Robot* LevelBuilder::createRobot(Team team, int health, int maxHealth, int attack, int level, int exp, int expToLvlUp,
                   const std::vector<std::string>& abilities) {
    
    int maxEnergy = 0;
    if (team == Team::Player) {
        maxEnergy = PLAYER_START_ENERGY;
    } else {
        maxEnergy = ENEMY_START_ENERGY;
    }

    Robot* robot = new Robot(team, attack, maxHealth, maxEnergy);
    robot->setHealth(health);
    robot->setLvl(level);
    robot->setExp(exp, expToLvlUp);

    for (const std::string& name: abilities) {
            if (name == "Лечение")
                robot->addAbility(new HealAbility());
            else if (name == "Удар вокруг")
                robot->addAbility(new MeleeAttackAbility());
            else if (name == "Дальний удар")
                robot->addAbility(new RangedAttackAbility());
            else if (name == "Телепортация")
                robot->addAbility(new TeleportAbility());
    }

    if (team == Team::Enemy && abilities.empty()) {
        if (rand() % 2 == 0) {
            robot->addAbility(new HealAbility());
        } else {
            robot->addAbility(new TeleportAbility());
        }
    }

    return robot;
}

void LevelBuilder::createPlayer(World& world, const PlayerStats* stats) {
    Robot* player;

    if (stats == nullptr) {
        player = createRobot(Team::Player, PLAYER_START_HP, PLAYER_START_HP, PLAYER_START_ATTACK, PLAYER_START_LVL, 
                             PLAYER_START_EXP, START_EXP_TO_LVL_UP, {});
    } else {
        player = createRobot(Team::Player, stats->health, stats->maxHealth, stats->attack, stats->lvl, stats->exp, stats->expToLvlUp,
                             stats->abilities);
    }

    Position startPos(1,1);
    while (!world.getField().getCell(startPos).isFree()) {
        startPos = Position(startPos.getX() + 1, startPos.getY());

        if (startPos.getX() >= world.getField().getWidth() - 1)
            startPos = Position(1, startPos.getY() + 1);
        
        if (startPos.getY() >= world.getField().getHeight() - 1)
            throw std::invalid_argument("Нет свободного места для игрока");
    }


    if (!placeRobot(world, player, startPos))
        throw std::invalid_argument("Не удалось разместить игрока");
}

void LevelBuilder::createEnemies(World& world, bool random, int curLevel) {

    std::vector<Position> positions;

    if (random) {
        int count = 1 + rand() % (3 + curLevel);

        for (int i = 0; i < count; ++i) {
            Position pos;
            
            do {
                pos = Position(1 + rand() % (world.getField().getWidth() - 2), 1 + rand() % (world.getField().getHeight() - 2));
            } while (!world.getField().getCell(pos).isFree());

            positions.push_back(pos);
        }
    } else {
        positions = {Position(18, 10), Position(10, 8), Position(15, 2)};
    }

    for (const Position& pos: positions) {

        int enemyHp = ENEMY_START_HP + (curLevel - 1) * 10;
        int enemyAttack = ENEMY_START_ATTACK + (curLevel - 1) * 3;

        Robot* enemy = createRobot(Team::Enemy, enemyHp, enemyHp, enemyAttack, curLevel,
                                   ENEMY_START_EXP, ENEMY_EXP_TO_LVL_UP, {});

        if (!placeRobot(world, enemy, pos))
            throw std::invalid_argument("Не удалось разместить врага");
    }
}

bool LevelBuilder::placeRobot(World& world, Robot* robot, const Position& position) {
    if (!world.addRobot(robot, position)) {
        delete robot;
        return false;
    }

    return true;
}

void LevelBuilder::generateCellStatuses(World& world) {
    GameField& field = world.getField();
    for (int y = 0; y < field.getHeight(); ++y) {
        for (int x = 0; x < field.getWidth(); ++x) {
            Position pos(x, y);
            Cell& cell = field.getCell(pos);

            if (cell.isPassable() && cell.getOccupant() == nullptr) {
                int chance = rand() % 100;

                if (chance < 2) {
                    cell.addStatus(getRandomStatusType());
                    cell.addStatus(getRandomStatusType());
                } else if (chance < 12) {
                    cell.addStatus(getRandomStatusType());
                }
            }
        }
    }
}

CellStatusType LevelBuilder::getRandomStatusType() {
    int r = rand() % 4;
    if (r == 0)
        return CellStatusType::Slow;
    if (r == 1)
        return CellStatusType::Overload;
    if (r == 2)
        return CellStatusType::Burn;
    return CellStatusType::Shield;
}