#pragma once
#include "World.h"
#include "LevelBuilder.h"

class FixedLevelStrategy {
public:
    FixedLevelStrategy(const std::string& filename = "level.txt");

    void generate(World& world, const PlayerStats* stats = nullptr);
    
    void nextLevel();

    int getCurrentLevel() const;

    bool hasNextLevel() const;

    void setCurrentLevel(int level);

private:
    std::string filename_;
    int currentLevel_;
};