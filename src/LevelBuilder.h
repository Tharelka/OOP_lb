#pragma once

#include "Position.h"
#include "Robot.h"
#include "World.h"
#include "HealAbility.h"
#include "MeleeAttackAbility.h"
#include "RangedAttackAbility.h"
#include "TeleportAbility.h"
#include "EntitiesStats.h"

class LevelBuilder {
public:
    void buildLevel(World& world, const PlayerStats* stats = nullptr, bool random = false, int level = 1);

    void buildFromFile(World& world, const std::string& filename, const PlayerStats* stats = nullptr);

    Robot* createRobot(Team team, int health, int maxHealth, int attack, int level, int exp, int expToLvlUp,
                       const std::vector<std::string>& abilities);

private:
    bool placeRobot(World& world, Robot* robot, const Position& position);

    void buildWalls(World& world, bool random);

    void createPlayer(World& world, const PlayerStats* stats);

    void createEnemies(World& world, bool random, int level);

    void generateCellStatuses(World& world);
    CellStatusType getRandomStatusType();
};