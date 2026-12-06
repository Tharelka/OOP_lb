#pragma once
#include <vector>
#include <string>

struct PlayerStats {
    int health;
    int maxHealth;
    int maxEnergy;
    int attack;
    int lvl;
    int exp;
    int expToLvlUp;
    std::vector<std::string> abilities;
};

struct EnemyStats {
    int health;
    int maxHealth;
    int attack;
    int level;
    int posX;
    int posY;
};