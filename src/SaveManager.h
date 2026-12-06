#pragma once
#include <string>
#include "World.h"
#include "EntitiesStats.h"
#include "Ability.h"

class SaveManager {
public:
    static bool save(const std::string& filename, const World& world, const PlayerStats& Pstats, int currentLvl);

    static bool load(const std::string& filename, World& world, PlayerStats& Pstats, Position& playerPos, std::vector<EnemyStats>& enemies,
                     int& currentLvl);
};