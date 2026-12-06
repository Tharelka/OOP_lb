#include "FixedLevelStrategy.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

FixedLevelStrategy::FixedLevelStrategy(const std::string& filename): filename_(filename), currentLevel_(1) {}

void FixedLevelStrategy::generate(World& world, const PlayerStats* stats) {
    LevelBuilder builder;
    builder.buildFromFile(world, filename_, stats);
}

void FixedLevelStrategy::nextLevel() {
    currentLevel_++;
}

int FixedLevelStrategy::getCurrentLevel() const {
    return 1;
}

bool FixedLevelStrategy::hasNextLevel() const {
    return false;
}

void FixedLevelStrategy::setCurrentLevel(int level) {
    currentLevel_ = level;
}