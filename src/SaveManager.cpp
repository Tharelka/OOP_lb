#include "SaveManager.h"
#include <fstream>
#include <iostream>

bool SaveManager::save(const std::string& filename, const World& world, const PlayerStats& Pstats, int currentLvl) {
    std::ofstream file(filename);
    if (!file.is_open())
        return false;
    
    file << currentLvl << "\n";

    file << Pstats.health << " " << Pstats.maxHealth << " " << Pstats.attack << " "
         << Pstats.lvl << " " << Pstats.exp << " " << Pstats.expToLvlUp << "\n";

    Position playerPos = world.getField().getPosRobot(world.getPlayer());
    file << playerPos.getX() << " " << playerPos.getY() << "\n";

    file << Pstats.abilities.size() << "\n";
    for (const std::string& name: Pstats.abilities)
        file << name << "\n";
    
    std::vector<Robot*> enemies;
    for (Robot* r: world.getRobots())
        if (r->getTeam() == Team::Enemy && r->isAlive())
            enemies.push_back(r);
    
    file << enemies.size() << "\n";
    for (Robot* enemy: enemies) {
        Position pos = world.getField().getPosRobot(*enemy);
        file << pos.getX() << " " << pos.getY() << " "
             << enemy->getHealth() << " " << enemy->getMaxHealth() << " "
             << enemy->getAttack() << " " << enemy->getLevel() << "\n";
    }
    
    int wallCount = 0;
    for (int y = 0; y < world.getField().getHeight(); ++y) {
        for (int x = 0; x < world.getField().getWidth(); ++x) {
            if (!world.getField().getCell(Position(x, y)).isPassable())
                wallCount++;
        }
    }

    file << wallCount << "\n";
    
    for (int y = 0; y < world.getField().getHeight(); ++y) {
        for (int x = 0; x < world.getField().getWidth(); ++x) {
            if (!world.getField().getCell(Position(x, y)).isPassable())
                file << x << " " << y << "\n";
        }
    }

    file.close();
    return true;
}

bool SaveManager::load(const std::string& filename, World& world, PlayerStats& Pstats, Position& playerPos, std::vector<EnemyStats>& enemies,
                       int& currentLvl) {
    std::ifstream file(filename);
    if(!file.is_open())
        return false;
    
    try {
        file >> currentLvl;

        file >> Pstats.health >> Pstats.maxHealth >> Pstats.attack
             >> Pstats.lvl >> Pstats.exp >> Pstats.expToLvlUp;
        
        int px, py;
        file >> px >> py;
        playerPos = Position(px, py);

        int abilityCount;
        file >> abilityCount;
        Pstats.abilities.clear();
        for (int i = 0; i < abilityCount; ++i) {
            std::string name;
            file >> name;
            Pstats.abilities.push_back(name);
        }

        int enemyCount;
        file >> enemyCount;
        enemies.clear();
        for (int i = 0; i < enemyCount; ++i) {
            EnemyStats es;
            file >> es.posX >> es.posY >> es.health >> es.maxHealth >> es.attack >> es.level;
            enemies.push_back(es);
        }


        int wallCount;
        file >> wallCount;
        for (int i = 0; i < wallCount; ++i) {
            int wx, wy;
            file >> wx >> wy;
            world.getField().getCell(Position(wx, wy)).setType(CellType::Wall);
        }

        file.close();
        return true;
    } catch (...) {
        return false;
    }
}