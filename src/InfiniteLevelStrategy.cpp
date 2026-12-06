#include "InfiniteLevelStrategy.h"

InfiniteLevelStrategy::InfiniteLevelStrategy(): currentLevel_(1) {}

void InfiniteLevelStrategy::generate(World& world, const PlayerStats* stats) {
    LevelBuilder builder;
    builder.buildLevel(world, stats, true, currentLevel_);
}

void InfiniteLevelStrategy::nextLevel() {
    currentLevel_++;
}

bool InfiniteLevelStrategy::hasNextLevel() {
    return true;
}

int InfiniteLevelStrategy::getCurrentLevel() {
    return currentLevel_;
}

void InfiniteLevelStrategy::setCurrentLevel(int level) {
    currentLevel_ = level;
}