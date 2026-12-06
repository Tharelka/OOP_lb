#include "RandomLevelStrategy.h"

RandomLevelStrategy::RandomLevelStrategy(): maxLevel_(COUNT_MAX_RANDOM_LEVEL), currentLevel_(1) {}

void RandomLevelStrategy::generate(World& world, const PlayerStats* stats) {
    LevelBuilder builder;
    builder.buildLevel(world, stats, true, currentLevel_);
}

void RandomLevelStrategy::nextLevel() {
    currentLevel_++;
}

bool RandomLevelStrategy::hasNextLevel() {
    return currentLevel_ < maxLevel_;
}

int RandomLevelStrategy::getCurrentLevel() {
    return currentLevel_;
}

void RandomLevelStrategy::setCurrentLevel(int level) {
    currentLevel_ = level;
}