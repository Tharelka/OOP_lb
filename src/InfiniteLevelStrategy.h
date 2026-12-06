#pragma once
#include "World.h"
#include "EntitiesStats.h"
#include "LevelBuilder.h"
#include "GameConfig.h"

class InfiniteLevelStrategy {
public:
    InfiniteLevelStrategy();

    void generate(World& world, const PlayerStats* stats = nullptr);

    void nextLevel();

    bool hasNextLevel();

    int getCurrentLevel();

    void setCurrentLevel(int level);

private:
    int currentLevel_;
};