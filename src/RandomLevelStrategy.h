#pragma once
#include "World.h"
#include "EntitiesStats.h"
#include "LevelBuilder.h"
#include "GameConfig.h"

class RandomLevelStrategy {
public:
    RandomLevelStrategy();

    void generate(World& world, const PlayerStats* stats = nullptr);

    void nextLevel();

    bool hasNextLevel();

    int getCurrentLevel();

    void setCurrentLevel(int level);

private:
    int currentLevel_;
    int maxLevel_;

    void generateRandomWalls(World& world);
    void createPlayer();
};